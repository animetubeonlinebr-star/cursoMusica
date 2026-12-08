#include "UI/SettingsComponent.h"

#include "UI/DatabaseSettingsComponent.h"
#include "UI/Design/Theme.h"

namespace cursomusica
{

namespace th = cursomusica::theme;

namespace
{
    // The stock DocumentWindow ignores its close button, so route it to the
    // owner that actually owns the window.
    class PathsWindow final : public juce::DocumentWindow
    {
    public:
        PathsWindow (const juce::String& name, juce::Colour backgroundColour)
            : juce::DocumentWindow (name, backgroundColour, juce::DocumentWindow::closeButton)
        {
        }

        std::function<void()> onClose;

        void closeButtonPressed() override
        {
            if (onClose)
                onClose();
        }
    };
}

// Bridges a list of plugin descriptions (available) or chain entries to a ListBox.
class SettingsComponent::PluginListModel final : public juce::ListBoxModel
{
public:
    enum class Kind { available, chain };

    PluginListModel (SettingsComponent& ownerToUse, Kind kindToUse)
        : owner (ownerToUse), kind (kindToUse)
    {
    }

    int getNumRows() override
    {
        if (kind == Kind::available)
            return (int) owner.selectableIndices().size();

        return owner.audioEngine.getPluginChain().getNumPlugins();
    }

    void paintListBoxItem (int row, juce::Graphics& g, int width, int height, bool selected) override
    {
        if (selected)
        {
            g.setColour (th::colour::accent.withAlpha (0.35f));
            g.fillRect (0, 0, width, height);
        }

        juce::String text;
        if (kind == Kind::available)
        {
            const auto types = owner.pluginHost.getKnownPluginList().getTypes();
            const auto selectable = owner.selectableIndices();
            if (row >= 0 && row < (int) selectable.size())
            {
                const int typeIndex = selectable[(size_t) row];
                if (typeIndex < types.size())
                    text = types[typeIndex].name + "  (" + types[typeIndex].manufacturerName + ")";
            }
        }
        else if (auto* plugin = owner.audioEngine.getPluginChain().getPlugin (row))
        {
            text = plugin->getName();
        }

        g.setColour (th::colour::textPrimary);
        g.setFont (th::type::makeFont (th::type::body));
        g.drawText (text, 8, 0, width - 16, height, juce::Justification::centredLeft, true);
    }

private:
    SettingsComponent& owner;
    Kind kind;
};

SettingsComponent::SettingsComponent (AudioEngine& engine, PluginHost& host, data::Storage& storageToUse)
    : audioEngine (engine), storage (storageToUse), pluginHost (host),
      audioPortsPanel (engine.getDeviceManager())
{
    titleLabel.setText ("Settings", juce::dontSendNotification);
    titleLabel.setFont (th::type::makeFont (th::type::title, true));
    titleLabel.setColour (juce::Label::textColourId, th::colour::textPrimary);
    addAndMakeVisible (titleLabel);

    closeButton.onClick = [this] { if (onCloseRequested) onCloseRequested(); };
    addAndMakeVisible (closeButton);

    // ---- Audio device ----------------------------------------------------
    addAndMakeVisible (audioPanel);

    // ASIO / WASAPI selection, input/output device, sample rate, buffer size and
    // channel routing all come from the stock JUCE selector, which is the
    // canonical UI for AudioDeviceManager.
    deviceSelector = std::make_unique<juce::AudioDeviceSelectorComponent> (
        audioEngine.getDeviceManager(),
        1, 2,   // input channels
        0, 2,   // output channels
        false,  // no MIDI input
        false,  // no MIDI output
        false,  // not stereo pairs
        true);  // hide advanced options behind a button
    deviceSelector->setSize (400, 300);
    audioPanel.addAndMakeVisible (*deviceSelector);

    // Explicit direction list, so a virtual mixer (VoiceMeeter) shows its ports
    // under the category the app really uses them in (REQ-023).
    audioPanel.addAndMakeVisible (audioPortsPanel);
    audioEngine.getDeviceManager().addChangeListener (this);

    // ---- VST3 chain ------------------------------------------------------
    addAndMakeVisible (pluginPanel);

    scanButton.onClick = [this]
    {
        scanStatus.setText ("Scanning...", juce::dontSendNotification);
        pluginHost.scanForPlugins (
            [this] (float progress, const juce::String& current)
            {
                scanStatus.setText ("Scanning " + juce::String (juce::roundToInt (progress * 100.0f))
                                        + "% — " + current,
                                    juce::dontSendNotification);
            },
            [this]
            {
                scanStatus.setText ("Scan finished.", juce::dontSendNotification);
                refreshPluginList();
            });
    };
    pluginPanel.addAndMakeVisible (scanButton);

    pathsButton.onClick = [this] { openSearchPathsWindow(); };
    pathsButton.setTooltip (juce::String::fromUTF8 ("Pastas onde procurar plugins VST3"));
    pluginPanel.addAndMakeVisible (pathsButton);

    databaseButton.onClick = [this] { openDatabaseWindow(); };
    databaseButton.setTooltip (juce::String::fromUTF8 ("Servidor PostgreSQL onde o progresso é espelhado"));
    pluginPanel.addAndMakeVisible (databaseButton);

    availableModel = std::make_unique<PluginListModel> (*this, PluginListModel::Kind::available);
    availableList.setModel (availableModel.get());
    availableList.setRowHeight (24);
    availableList.setColour (juce::ListBox::backgroundColourId, th::colour::surfaceRaised);
    pluginPanel.addAndMakeVisible (availableList);

    addButton.onClick = [this] { addSelectedPluginToChain(); };
    pluginPanel.addAndMakeVisible (addButton);

    chainModel = std::make_unique<PluginListModel> (*this, PluginListModel::Kind::chain);
    chainList.setModel (chainModel.get());
    chainList.setRowHeight (24);
    chainList.setColour (juce::ListBox::backgroundColourId, th::colour::surfaceRaised);
    pluginPanel.addAndMakeVisible (chainList);

    removeButton.onClick = [this] { removeSelectedChainPlugin(); };
    editorButton.onClick = [this] { openEditorForSelectedChainPlugin(); };
    pluginPanel.addAndMakeVisible (removeButton);
    pluginPanel.addAndMakeVisible (editorButton);

    scanStatus.setText ("Not scanned yet.", juce::dontSendNotification);
    scanStatus.setFont (th::type::makeFont (th::type::caption));
    scanStatus.setColour (juce::Label::textColourId, th::colour::textSecondary);
    pluginPanel.addAndMakeVisible (scanStatus);

    pluginHost.loadKnownPlugins();
    refreshPluginList();
    refreshChainList();

    setSize (900, 620);
}

SettingsComponent::~SettingsComponent()
{
    audioEngine.getDeviceManager().removeChangeListener (this);
    closeSearchPathsWindow();
    closeDatabaseWindow();
}

void SettingsComponent::changeListenerCallback (juce::ChangeBroadcaster* source)
{
    if (source == &audioEngine.getDeviceManager())
        audioPortsPanel.refresh();
}

void SettingsComponent::paint (juce::Graphics& g)
{
    g.fillAll (th::colour::background);
}

void SettingsComponent::refreshPluginList()
{
    availableList.updateContent();
    availableList.repaint();
}

std::vector<int> SettingsComponent::selectableIndices() const
{
    const auto types = pluginHost.getKnownPluginList().getTypes();

    std::vector<juce::String> available, chained;
    available.reserve ((size_t) types.size());
    for (const auto& type : types)
        available.push_back (audio::pluginchain::stableKey (type.pluginFormatName, type.name,
                                                            type.uniqueId, type.deprecatedUid));

    const int chainCount = audioEngine.getPluginChain().getNumPlugins();
    chained.reserve ((size_t) chainCount);
    for (int i = 0; i < chainCount; ++i)
        if (auto* plugin = audioEngine.getPluginChain().getPlugin (i))
        {
            const auto d = plugin->getPluginDescription();
            chained.push_back (audio::pluginchain::stableKey (d.pluginFormatName, d.name,
                                                              d.uniqueId, d.deprecatedUid));
        }

    return audio::pluginchain::selectableIndices (available, chained);
}

void SettingsComponent::refreshChainList()
{
    chainList.updateContent();
    chainList.repaint();
}

void SettingsComponent::addSelectedPluginToChain()
{
    const int row = availableList.getSelectedRow();
    const auto selectable = selectableIndices();

    if (row < 0 || row >= (int) selectable.size())
        return;

    const auto types = pluginHost.getKnownPluginList().getTypes();
    const int typeIndex = selectable[(size_t) row];
    if (typeIndex >= types.size())
        return;

    juce::String error;
    auto instance = pluginHost.createInstance (types[typeIndex],
                                              audioEngine.getCurrentSampleRate(),
                                              audioEngine.getCurrentBlockSize(),
                                              error);

    if (instance == nullptr)
    {
        scanStatus.setText ("Could not load plugin: " + error, juce::dontSendNotification);
        return;
    }

    audioEngine.getPluginChain().addPlugin (std::move (instance));
    audioEngine.preparePluginChain();

    // The plugin now lives in the chain: it must leave the upper panel (REQ-024).
    refreshChainList();
    refreshPluginList();
}

void SettingsComponent::removeSelectedChainPlugin()
{
    const int row = chainList.getSelectedRow();
    if (row < 0)
        return;

    audioEngine.getPluginChain().removePlugin (row);

    // Back to the upper panel: it can be added again.
    refreshChainList();
    refreshPluginList();
}

void SettingsComponent::openEditorForSelectedChainPlugin()
{
    const int row = chainList.getSelectedRow();
    if (auto* plugin = audioEngine.getPluginChain().getPlugin (row))
    {
        if (! plugin->hasEditor())
        {
            scanStatus.setText ("This plugin has no editor.", juce::dontSendNotification);
            return;
        }

        if (auto* editor = plugin->createEditorIfNeeded())
        {
            editorWindow = std::make_unique<juce::DocumentWindow> (
                plugin->getName(),
                th::colour::background,
                juce::DocumentWindow::closeButton);

            editorWindow->setUsingNativeTitleBar (true);
            editorWindow->setContentOwned (editor, true);
            editorWindow->setResizable (true, true);
            editorWindow->centreWithSize (editorWindow->getWidth(), editorWindow->getHeight());
            editorWindow->setVisible (true);
        }
    }
}

void SettingsComponent::openSearchPathsWindow()
{
    if (searchPathsWindow != nullptr)
    {
        searchPathsWindow->toFront (true);
        return;
    }

    auto content = std::make_unique<PluginPathsComponent> (pluginHost.getSearchPaths());
    content->onCloseRequested = [this] { closeSearchPathsWindow(); };
    content->onPathsChanged = [this] { searchPathsChanged(); };

    auto window = std::make_unique<PathsWindow> (juce::String::fromUTF8 ("Pastas de plugins VST3"),
                                                 th::colour::background);
    window->onClose = [this] { closeSearchPathsWindow(); };
    searchPathsWindow = std::move (window);

    searchPathsWindow->setUsingNativeTitleBar (true);
    searchPathsWindow->setContentOwned (content.release(), true);
    searchPathsWindow->setResizable (true, false);
    searchPathsWindow->centreWithSize (searchPathsWindow->getWidth(), searchPathsWindow->getHeight());
    searchPathsWindow->setVisible (true);
}

void SettingsComponent::closeSearchPathsWindow()
{
    if (searchPathsWindow != nullptr)
    {
        searchPathsWindow->setVisible (false);
        searchPathsWindow.reset();
    }
}

void SettingsComponent::searchPathsChanged()
{
    pluginHost.saveSearchPaths();
    refreshPluginList();
}

void SettingsComponent::openDatabaseWindow()
{
    if (databaseWindow != nullptr)
    {
        databaseWindow->toFront (true);
        return;
    }

    // Start from what is already configured (Settings window first, environment
    // as fallback), so opening the window never silently blanks a working setup.
    auto current = storage.getBootstrap().getDatabaseConfig();

    if (! current.isEnabled())
    {
        const auto fromEnv = data::PostgresConfig::fromEnvironment();

        if (fromEnv.isEnabled())
            current = fromEnv;
    }

    auto content = std::make_unique<DatabaseSettingsComponent> (current);
    content->onCloseRequested = [this] { closeDatabaseWindow(); };
    content->onSave = [this] (const data::PostgresConfig& config)
    {
        auto& bootstrap = storage.getBootstrap();
        bootstrap.setDatabaseConfig (config);
        bootstrap.setUsesPostgres (config.host.isNotEmpty());
        storage.reopen();
    };

    auto window = std::make_unique<PathsWindow> (juce::String::fromUTF8 ("Banco de dados do progresso"),
                                                 th::colour::background);
    window->onClose = [this] { closeDatabaseWindow(); };
    databaseWindow = std::move (window);

    databaseWindow->setUsingNativeTitleBar (true);
    databaseWindow->setContentOwned (content.release(), true);
    databaseWindow->setResizable (false, false);
    databaseWindow->centreWithSize (databaseWindow->getWidth(), databaseWindow->getHeight());
    databaseWindow->setVisible (true);
}

void SettingsComponent::closeDatabaseWindow()
{
    if (databaseWindow != nullptr)
    {
        databaseWindow->setVisible (false);
        databaseWindow.reset();
    }
}

void SettingsComponent::resized()
{
    auto bounds = getLocalBounds().reduced (th::spacing::lg);

    auto header = bounds.removeFromTop (40);
    closeButton.setBounds (header.removeFromRight (90).reduced (0, 4));
    titleLabel.setBounds (header);

    bounds.removeFromTop (th::spacing::md);

    auto left = bounds.removeFromLeft (bounds.getWidth() / 2 - th::spacing::sm);
    bounds.removeFromLeft (th::spacing::md);
    auto right = bounds;

    audioPanel.setBounds (left);

    auto audioContent = audioPanel.getContentBounds();

    // Upper part: the stock selector (device, rate, buffer, channel routing).
    // Lower part: the explicit direction list that names each port the way the
    // app uses it (REQ-023).
    auto portsArea = audioContent.removeFromBottom (juce::jmin (audioContent.getHeight() / 2, 220));
    audioContent.removeFromBottom (th::spacing::sm);

    if (deviceSelector != nullptr)
        deviceSelector->setBounds (audioContent);

    audioPortsPanel.setBounds (portsArea);

    pluginPanel.setBounds (right);

    auto content = pluginPanel.getContentBounds();

    auto topRow = content.removeFromTop (32);
    scanButton.setBounds (topRow.removeFromLeft (100));
    topRow.removeFromLeft (th::spacing::sm);
    databaseButton.setBounds (topRow.removeFromRight (140));
    topRow.removeFromRight (th::spacing::sm);
    pathsButton.setBounds (topRow.removeFromRight (110));
    topRow.removeFromRight (th::spacing::sm);
    scanStatus.setBounds (topRow);

    content.removeFromTop (th::spacing::md);

    // Upper half: available plugins with the add action underneath.
    auto availableArea = content.removeFromTop (content.getHeight() / 2);
    auto addRow = availableArea.removeFromBottom (32);
    availableArea.removeFromBottom (th::spacing::sm);
    availableList.setBounds (availableArea);
    addButton.setBounds (addRow.removeFromLeft (juce::jmin (200, addRow.getWidth())));

    content.removeFromTop (th::spacing::md);

    // Lower half: the input chain with its actions underneath.
    auto chainArea = content;
    auto chainButtons = chainArea.removeFromBottom (32);
    chainArea.removeFromBottom (th::spacing::sm);
    chainList.setBounds (chainArea);

    const int half = (chainButtons.getWidth() - th::spacing::sm) / 2;
    removeButton.setBounds (chainButtons.removeFromLeft (half));
    chainButtons.removeFromLeft (th::spacing::sm);
    editorButton.setBounds (chainButtons);
}

} // namespace cursomusica
