#include <juce_core/juce_core.h>

#include <algorithm>
#include <cmath>
#include <iostream>
#include <map>
#include <set>
#include <utility>
#include <vector>

#include "Audio/AudioPortClassifier.h"
#include "Audio/DeviceSettings.h"
#include "Audio/Metronome.h"
#include "Audio/MonitorMix.h"
#include "Audio/PitchDetector.h"
#include "Audio/PluginChainModel.h"
#include "Audio/PluginSearchPaths.h"
#include "UI/PairedSlots.h"
#include "Course/Content/Diagrams.h"
#include "Course/Content/Topics.h"
#include "Course/Content/ScoreNotes.h"
#include "Course/ExerciseEvaluator.h"
#include "Course/Intervals.h"
#include "Course/BackingProgression.h"
#include "Course/ApostilaLabel.h"
#include "Course/PatternSignature.h"
#include "Course/ModuleCatalog.h"
#include "Audio/BackingTrack.h"
#include "Course/NoteMath.h"
#include "Course/PracticeSession.h"
#include "Course/ProgressionRule.h"
#include "Course/QuizSession.h"
#include "Course/TempoGrid.h"
#include "Course/ExerciseFilter.h"
#include "Course/Transposition.h"
#include "Course/ProgressStore.h"
#include "Data/AppSettings.h"
#include "Data/Bootstrap.h"
#include "Data/LocalDataStore.h"
#include "Data/ProgressDatabase.h"
#include "Data/UserAccounts.h"

// Minimal dependency-free test runner for the pure course logic (QA).
// Runs on the build machine with no audio device, so it is CI-friendly.

namespace
{
    int failures = 0;
    int checks = 0;

    void check (bool condition, const juce::String& what)
    {
        ++checks;
        if (! condition)
        {
            ++failures;
            std::cout << "  FAIL: " << what << "\n";
        }
    }

    void checkClose (double actual, double expected, double tolerance, const juce::String& what)
    {
        check (std::abs (actual - expected) <= tolerance,
               what + " (expected " + juce::String (expected, 3)
                    + ", got " + juce::String (actual, 3) + ")");
    }

    void testNoteMath()
    {
        std::cout << "NoteMath\n";
        using namespace cursomusica::music;

        checkClose (midiToFrequency (69.0), 440.0, 0.01, "A4 = 440 Hz");
        checkClose (midiToFrequency (69.0, 432.0), 432.0, 0.01, "A4 respects reference pitch");
        checkClose (midiToFrequency (60.0), 261.6256, 0.01, "C4 frequency");

        const auto a4 = analyseFrequency (440.0);
        check (a4.valid && a4.name == "A" && a4.octave == 4, "440 Hz is A4");
        checkClose (a4.cents, 0.0, 0.5, "A4 has no cents deviation");

        const auto sharp = analyseFrequency (440.0 * std::pow (2.0, 10.0 / 1200.0));
        checkClose (sharp.cents, 10.0, 1.0, "detunes by ~10 cents");

        check (analyseFrequency (0.0).valid == false, "silence is not a note");

        check (noteNameToMidi ("C4") == 60, "C4 -> 60");
        check (noteNameToMidi ("C#4") == 61, "C#4 -> 61");
        check (noteNameToMidi ("Db4") == 61, "Db4 -> 61");
        check (noteNameToMidi ("A4") == 69, "A4 -> 69");
        check (noteNameToMidi ("E2") == 40, "E2 -> 40");
        check (noteNameToMidi ("H4") == -1, "invalid letter rejected");

        check (midiToNoteName (61) == "C#4", "61 -> C#4");
    }

    void testEvaluator()
    {
        std::cout << "ExerciseEvaluator\n";
        using namespace cursomusica::course;

        const std::vector<TargetNote> scale { { 60, "C4" }, { 62, "D4" }, { 64, "E4" } };

        const std::vector<NoteEvent> perfect { { 0.0, 60, 2.0f }, { 0.5, 62, -3.0f }, { 1.0, 64, 0.0f } };
        const auto perfectResult = evaluator::evaluateSequence (scale, perfect);
        check (perfectResult.matched == 3 && perfectResult.passed, "perfect run passes");

        const std::vector<NoteEvent> sloppy { { 0.0, 60, 60.0f }, { 0.5, 62, 0.0f }, { 1.0, 64, 0.0f } };
        check (evaluator::evaluateSequence (scale, sloppy).matched == 2, "out-of-tune note is not counted");

        const std::vector<NoteEvent> wrongNote { { 0.0, 61, 0.0f }, { 0.5, 60, 0.0f }, { 1.0, 62, 0.0f }, { 1.5, 64, 0.0f } };
        check (evaluator::evaluateSequence (scale, wrongNote).matched == 3, "wrong note does not block the sequence");

        checkClose (evaluator::accuracyOf (9, 10), 0.9, 1e-9, "9/10 = 0.9");
        check (evaluator::gatePassed (0.90), "90% passes the gate");
        check (! evaluator::gatePassed (0.899), "89.9% fails the gate");
        checkClose (evaluator::accuracyOf (1, 1), 1.0, 1e-9, "1/1 is 100% (guard lives in the PO rule)");

        checkClose (evaluator::chordCoverage ({ 0, 4, 7 }, { 0, 4, 7, 2 }), 1.0, 1e-9, "full chord covered");
        checkClose (evaluator::chordCoverage ({ 0, 4, 7 }, { 0, 4 }), 2.0 / 3.0, 1e-6, "two of three notes");
        check (! evaluator::chordPassed ({ 0, 4, 7 }, { 0, 4 }), "2/3 chord fails the gate");
    }

    void testTempoGrid()
    {
        std::cout << "TempoGrid\n";
        using namespace cursomusica::course;

        const TempoGrid grid (60.0, TempoGrid::Subdivision::quarter);
        checkClose (grid.getTickInterval(), 1.0, 1e-9, "60 BPM quarter = 1 s");
        check (grid.isOnGrid (0.0), "beat 0 is on the grid");
        check (grid.isOnGrid (2.0), "beat 2 is on the grid");
        check (! grid.isOnGrid (0.5), "half a beat is off the grid");

        const TempoGrid eighth (120.0, TempoGrid::Subdivision::eighth);
        checkClose (eighth.getTickInterval(), 0.25, 1e-9, "120 BPM eighth = 0.25 s");

        const std::vector<double> onBeat { 0.0, 1.0, 2.0, 3.0 };
        checkClose (TempoGrid::onGridRatio (onBeat, grid), 1.0, 1e-9, "all notes on the grid");

        const std::vector<double> halfOff { 0.0, 0.5, 1.0, 1.5 };
        checkClose (TempoGrid::onGridRatio (halfOff, grid), 0.5, 1e-9, "half the notes on the grid");

        const std::vector<double> candidates { 60.0, 80.0, 100.0 };

        // Notes exactly on the 100 BPM grid: the top candidate is reached and
        // the lower ones fail because their grid no longer lines up.
        const std::vector<double> onFastGrid { 0.0, 0.6, 1.2, 1.8 };
        const double achieved = TempoGrid::achievedBpm (onFastGrid, TempoGrid::Subdivision::quarter, candidates, 0.9);
        checkClose (achieved, 100.0, 1e-9, "notes on the 100 BPM grid yield 100 BPM");

        // A slow, steady player only ever satisfies the 60 BPM grid.
        const std::vector<double> onSlowGrid { 0.0, 1.0, 2.0, 3.0 };
        checkClose (TempoGrid::achievedBpm (onSlowGrid, TempoGrid::Subdivision::quarter, candidates, 0.9),
                    60.0, 1e-9, "steady 60 BPM notes yield 60 BPM, not 100");

        const double none = TempoGrid::achievedBpm ({ 0.5, 1.5 }, TempoGrid::Subdivision::quarter, candidates, 0.9);
        checkClose (none, 0.0, 1e-9, "notes off the grid reach no BPM");
    }

    void testQuizSession()
    {
        std::cout << "QuizSession\n";
        using namespace cursomusica::course;

        cursomusica::Exercise quiz;
        quiz.id = "EX-1.A.1";
        quiz.quiz = {
            { "Q1", { "a", "b", "c" }, 1 },
            { "Q2", { "a", "b", "c" }, 2 },
            { "Q3", { "a", "b", "c" }, 0 },
        };

        QuizSession session;
        session.start (quiz);
        check (session.isRunning(), "quiz starts running");
        check (session.getNumQuestions() == 3, "quiz exposes its three questions");
        check (session.currentQuestion() != nullptr, "first question is on screen");
        check (session.currentQuestion()->prompt == "Q1", "first question is Q1");

        session.answer (1);   // correct
        check (session.getState().answered == 1, "one question answered");
        check (session.getState().correct == 1, "the correct answer scores");
        check (session.currentQuestion()->prompt == "Q2", "advances to the next question");

        session.answer (0);   // wrong
        session.answer (0);   // correct (Q3)

        const auto& state = session.getState();
        check (! state.running, "quiz stops after the last question");
        check (state.finished, "quiz is finished");
        check (state.correct == 2 && state.answered == 3, "two of three correct");
        checkClose (state.accuracy, 2.0 / 3.0, 1e-6, "accuracy is 2/3");
        check (! state.passed, "2/3 fails the 90% gate");
        check (session.currentQuestion() == nullptr, "no question left on screen");

        // A perfect run passes the same gate as the playable exercises.
        QuizSession perfect;
        perfect.start (quiz);
        perfect.answer (1);
        perfect.answer (2);
        perfect.answer (0);
        checkClose (perfect.getState().accuracy, 1.0, 1e-9, "perfect quiz is 100%");
        check (perfect.getState().passed, "perfect quiz passes the gate");

        // An empty quiz never runs.
        cursomusica::Exercise empty;
        QuizSession none;
        none.start (empty);
        check (! none.isRunning(), "a quiz with no questions does not run");
    }

    void testPracticeSession()
    {
        std::cout << "PracticeSession\n";
        using namespace cursomusica::course;

        // A note-sequence exercise: E2 then A2, at 60 BPM.
        cursomusica::Exercise sequence;
        sequence.id = "EX-1.D.1";
        sequence.targets = { { 40, "E2" }, { 45, "A2" } };

        PracticeSession session;
        session.start (sequence, 60, 0.75f);
        check (session.isRunning(), "session starts running");
        check (session.getTargetBpm() == 60, "inherits the module BPM");

        session.consume ({ { 0.0, 40, 0.0f }, { 1.0, 45, 0.0f } });
        session.finish();

        const auto& state = session.getState();
        check (state.matched == 2, "both notes matched");
        checkClose (state.accuracy, 1.0, 1e-9, "100% accuracy");
        checkClose (state.onGridRatio, 1.0, 1e-9, "both notes on the grid");
        check (state.passed, "a clean run passes both gates");

        // A chord progression (the gate): C then G, each covered in turn.
        cursomusica::Exercise gate;
        gate.id = "GATE-1";
        gate.chordProgression = { { 0, 4, 7 }, { 7, 11, 2 } };

        PracticeSession gateSession;
        gateSession.start (gate, 60, 0.75f);
        gateSession.consume ({ { 0.0, 60, 0.0f }, { 0.1, 64, 0.0f }, { 0.2, 67, 0.0f },
                               { 1.0, 67, 0.0f }, { 1.1, 71, 0.0f }, { 1.2, 62, 0.0f } });
        gateSession.finish();

        const auto& gateState = gateSession.getState();
        check (gateState.matched == 2, "both chords recognised in order");
        check (gateState.passed, "gate progression passes at 60 BPM");

        // Out-of-tune playing must fail the accuracy gate.
        PracticeSession sloppy;
        sloppy.start (sequence, 60, 0.75f);
        sloppy.consume ({ { 0.0, 40, 80.0f }, { 1.0, 45, 0.0f } });
        sloppy.finish();
        check (! sloppy.getState().accuracyPassed, "detuned note fails the accuracy gate");
    }

    // The student may choose the metronome tempo, but a run below the goal does
    // not conclude the exercise (REQ-015, client 2026-11-19).
    void testTempoGate()
    {
        std::cout << "PracticeSession tempo gate\n";
        using namespace cursomusica::course;

        cursomusica::Exercise sequence;
        sequence.id = "EX-11.B.2";
        sequence.targets = { { 40, "E2" }, { 45, "A2" } };
        sequence.usesGrid = true;    // the tempo gate only applies where the grid does

        // Practicing at the goal concludes the exercise.
        PracticeSession atGoal;
        atGoal.start (sequence, 100, 0.82f, 100);
        check (atGoal.getTargetBpm() == 100, "target BPM comes from the module");
        check (atGoal.getPracticeBpm() == 100, "the chosen tempo is the practice tempo");
        atGoal.consume ({ { 0.0, 40, 0.0f }, { 0.6, 45, 0.0f } });
        atGoal.finish();
        check (atGoal.getState().tempoPassed, "practicing at the goal passes the tempo gate");
        check (atGoal.getState().passed, "a clean run at the goal concludes the exercise");

        // Practicing slower is allowed, but it does not conclude the exercise.
        PracticeSession slower;
        slower.start (sequence, 100, 0.82f, 80);
        slower.consume ({ { 0.0, 40, 0.0f }, { 0.75, 45, 0.0f } });
        slower.finish();
        const auto& slowState = slower.getState();
        checkClose (slowState.accuracy, 1.0, 1e-9, "the slow run is still 100% accurate");
        check (slowState.accuracyPassed, "the slow run passes the accuracy gate");
        check (! slowState.tempoPassed, "practicing below the goal fails the tempo gate");
        check (! slowState.passed, "a slow run does not conclude the exercise");
        check (slowState.practiceBpm == 80 && slowState.targetBpm == 100,
               "the verdict carries both tempos");
        check (slowState.message.containsIgnoreCase ("BPM"),
               "the message explains the tempo shortfall");

        // Above the goal is fine: the goal is a floor, not a ceiling.
        PracticeSession faster;
        faster.start (sequence, 100, 0.82f, 120);
        faster.consume ({ { 0.0, 40, 0.0f }, { 0.5, 45, 0.0f } });
        faster.finish();
        check (faster.getState().tempoPassed, "practicing above the goal passes");
        check (faster.getState().passed, "a run above the goal concludes the exercise");

        // Module 1 does not grade tempo: the dash in the header is not a gate.
        PracticeSession noTempoModule;
        noTempoModule.start (sequence, 60, 0.75f, 40, false);
        noTempoModule.consume ({ { 0.0, 40, 0.0f }, { 1.0, 45, 0.0f } });
        noTempoModule.finish();
        check (! noTempoModule.getState().tempoGated, "module 1 disables the tempo gate");
        check (noTempoModule.getState().tempoPassed, "no tempo gate means the tempo passes");

        // An exercise the app does not measure against the grid (interval
        // identification, improvisation) has no tempo to hold: grading it would
        // make it impossible to conclude.
        cursomusica::Exercise offGrid = sequence;
        offGrid.usesGrid = false;
        PracticeSession offGridSession;
        offGridSession.start (offGrid, 100, 0.82f, 50);
        offGridSession.consume ({ { 0.0, 40, 0.0f }, { 2.0, 45, 0.0f } });
        offGridSession.finish();
        check (! offGridSession.getState().tempoGated,
               "an exercise outside the grid is not tempo gated");
        check (offGridSession.getState().tempoPassed,
               "an off-grid exercise passes the tempo gate whatever the tempo");

        // A quiz has no tempo: it is answered, not played.
        cursomusica::Exercise quiz;
        quiz.id = "EX-11.QUIZ";
        quiz.quiz = { { "Q1", { "a", "b" }, 0 } };
        PracticeSession quizSession;
        quizSession.start (quiz, 100, 0.82f, 60);
        check (! quizSession.getState().tempoGated, "a quiz is not tempo gated");
    }
}

void testProgression()
{
    using namespace cursomusica::course::progress;

    check (isUnlocked (1, 0), "module 1 is always unlocked");
    check (! isUnlocked (2, 0), "module 2 is locked until module 1 is passed");
    check (isUnlocked (2, 1), "passing module 1 unlocks module 2");
    check (! isUnlocked (3, 1), "module 3 stays locked after only module 1");
    check (isUnlocked (3, 2), "passing module 2 unlocks module 3");
    check (highestUnlocked (0) == 1, "nothing passed unlocks only module 1");
    check (highestUnlocked (4) == 5, "passing up to module 4 unlocks module 5");
}

void testAudioPortClassifier()
{
    std::cout << "AudioPortClassifier\n";
    using namespace cursomusica::audio;

    // Ordinary hardware keeps the direction the backend reported.
    check (classifyAudioPort ("Microfone (Logi C270 HD WebCam)", true) == PortKind::capture,
           "a real microphone stays a capture port");
    check (classifyAudioPort ("Alto-falantes (USB Audio Device)", false) == PortKind::playback,
           "real speakers stay a playback port");

    // VoiceMeeter names its ports from the mixer's side (REQ-023): the raw name
    // looks swapped, so the classifier must correct it.
    check (classifyAudioPort ("Voicemeeter Input (VB-Audio Voicemeeter VAIO)", false) == PortKind::playback,
           "Voicemeeter Input is a playback target for the app");
    check (classifyAudioPort ("Voicemeeter AUX Input (VB-Audio Voicemeeter VAIO)", false) == PortKind::playback,
           "Voicemeeter AUX Input is a playback target for the app");
    check (classifyAudioPort ("Voicemeeter In 3 (VB-Audio Voicemeeter VAIO)", false) == PortKind::playback,
           "Voicemeeter In N is a playback target for the app");
    check (classifyAudioPort ("Voicemeeter VAIO3 Input (VB-Audio Voicemeeter VAIO)", false) == PortKind::playback,
           "Voicemeeter VAIO3 Input is a playback target for the app");

    check (classifyAudioPort ("Voicemeeter Out A1 (VB-Audio Voicemeeter VAIO)", true) == PortKind::capture,
           "Voicemeeter Out A1 is a capture source for the app");
    check (classifyAudioPort ("Voicemeeter Out B1 (VB-Audio Voicemeeter VAIO)", true) == PortKind::capture,
           "Voicemeeter Out B1 is a capture source for the app");

    check (classifyAudioPort ("CABLE Input (VB-Audio Virtual Cable)", false) == PortKind::playback,
           "VB-Audio CABLE Input is a playback target for the app");
    check (classifyAudioPort ("CABLE Output (VB-Audio Virtual Cable)", true) == PortKind::capture,
           "VB-Audio CABLE Output is a capture source for the app");
    check (classifyAudioPort ("CABLE In 16ch (VB-Audio Virtual Cable)", false) == PortKind::playback,
           "CABLE In 16ch (as in the VoiceMeeter screenshot) is a playback target");

    // Even when the backend mislabels a virtual port, the name wins.
    check (classifyAudioPort ("Voicemeeter Input (VB-Audio Voicemeeter VAIO)", true) == PortKind::playback,
           "a mislabelled virtual input is still corrected to playback");

    check (isVirtualMixerPort ("Voicemeeter Out A1 (VB-Audio Voicemeeter VAIO)"),
           "VoiceMeeter ports are recognised as virtual mixer ports");
    check (! isVirtualMixerPort ("Alto-falantes (High Definition Audio Device)"),
           "ordinary hardware is not a virtual mixer port");
}

// Generic catalog-shape rule, valid for any set of implemented modules. The
// Etapas (3..10) are implemented in parallel branches, each from `test`, so a
// branch that lands module 5 while 3 and 4 are still placeholders must not
// break — and must not conflict with the branches for 3 and 4. The rule is
// therefore invariant under any implemented subset:
//   (a) every number 1..20 appears exactly once in getModules();
//   (b) the anchor of "from 1" holds: module 1 is implemented;
//   (c) every module marked implemented really carries lessons and exercises,
//       and findModule() returns it.
// This replaces the old "modules 3..20 are placeholders" assertion, which
// stopped being true as soon as a later module landed. Strict contiguity from 1
// is deliberately NOT asserted: with one Etapa per branch, a branch delivering
// module 5 alone (3 and 4 pending) would fail it, and so would the branch for 4.
void checkModuleCatalogShape (const std::vector<cursomusica::CourseModule>& modules)
{
    using namespace cursomusica;
    std::cout << "ModuleCatalogShape\n";

    // (a) unique numbers, covering 1..20.
    for (int number = 1; number <= 20; ++number)
    {
        int occurrences = 0;
        for (const auto& m : modules)
            if (m.number == number)
                ++occurrences;
        check (occurrences == 1,
               juce::String ("module ") + juce::String (number) + " is listed exactly once");
    }

    // (b) the "from 1" anchor.
    const auto* first = ModuleCatalog::findModule (1);
    check (first != nullptr && first->implemented, "module 1 is implemented (anchor)");

    // (c) an implemented module carries content and exercises, and is found.
    for (const auto& m : modules)
        if (m.implemented)
        {
            check (! m.lessons.empty(),
                   juce::String ("implemented module ") + juce::String (m.number) + " has lessons");
            check (! m.exercises.empty(),
                   juce::String ("implemented module ") + juce::String (m.number) + " has exercises");
            const auto* found = ModuleCatalog::findModule (m.number);
            check (found != nullptr && found->implemented,
                   juce::String ("findModule(") + juce::String (m.number)
                       + ") returns the implemented module");
        }
}

// Apostila labels — the catalogue stores file stems (REQ-006) and the UI prints
// them. A stem is not student-facing text: one of them carries a layout artifact
// from the site the PDF came from. The label must be readable and must never leak
// the artifact; every cited stem must resolve to a label distinct from itself.
void testApostilaLabels()
{
    std::cout << "ApostilaLabels\n";
    using namespace cursomusica;

    const juce::String artifact = "pdf-p-classtruncatedtext-module-lineclamped-85ulhh-style-max-lines5"
                                  "bohumil-med-teoria-da-musica-5-edicao-p";
    const auto artifactLabel = course::apostilaLabel (artifact);
    check (! artifactLabel.containsIgnoreCase ("classtruncatedtext"),
           "the layout artifact never reaches the student");
    check (! artifactLabel.containsIgnoreCase ("max-lines"),
           "the layout artifact tail never reaches the student");
    check (artifactLabel.containsIgnoreCase ("Bohumil"),
           "the corrupted stem still names the author (Bohumil Med)");
    check (artifactLabel.containsIgnoreCase ("Teoria"),
           "the corrupted stem still names the work (Teoria da Música)");

    // Every stem the catalogue cites gets a label; no label is the stem itself
    // and none keeps the "pdf-" prefix.
    int cited = 0;
    for (int n = 1; n <= 20; ++n)
    {
        const auto* m = ModuleCatalog::findModule (n);
        if (m == nullptr)
            continue;
        for (const auto& stem : m->sources)
        {
            ++cited;
            const auto label = course::apostilaLabel (stem);
            check (label.isNotEmpty(), "cited apostila has a label: " + stem);
            check (label != stem, "label is not the raw stem: " + stem);
            check (! label.startsWith ("pdf-"), "label drops the file prefix: " + stem);
            check (! label.containsIgnoreCase ("classtruncatedtext"),
                   "label has no layout artifact: " + stem);
        }
    }
    check (cited > 0, "the catalogue cites at least one apostila");

    // Unknown stems still degrade to words, never to the artifact.
    const auto unknown = course::apostilaLabel ("pdf-algum-material-novo");
    check (unknown == "algum material novo", "unknown stem is read as words");
}

void testModuleCatalog()
{
    using namespace cursomusica;

    const auto& modules = ModuleCatalog::getModules();
    check (modules.size() == 20, "catalogue has 20 modules");

    const auto* m1 = ModuleCatalog::findModule (1);
    check (m1 != nullptr, "module 1 exists");
    if (m1 == nullptr)
        return;

    check (m1->implemented, "module 1 is implemented");
    check (m1->lessons.size() == 9, "module 1 has nine explanation blocks (REQ-003)");
    check (m1->lessons.front().id == "A" && m1->lessons.back().id == "I",
           "module 1 blocks run A..I in order");

    // Counting cells backing the metronome grid (REQ-015).
    check (m1->rhythm.size() == 3, "module 1 teaches the three basic counting cells");
    check (m1->rhythm.front().syllable == juce::String::fromUTF8 ("TÁ"),
           "quarter-note cell is counted TÁ");

    // Curated apostilas backing the blocks (REQ-006, CM-012).
    check (m1->sources.size() == 7, "module 1 cites its curated apostilas");
    check (m1->sources.contains ("pdf-fraseado-melodico"),
           "CAGED source (fraseado-melodico) is cited");
    check (m1->sources.contains ("pdf-desvendando-os-segredos-da-guitarra-fusion"),
           "harmony source (fusion) is cited");
    check (m1->sources.contains (
               "pdf-caged-e-derivaoes-de-acordes-marcelo-mello-apostila-de-violao-e-guitarra-vol1"),
           "CAGED source (marcelo-mello) added in the 2026-11-04 review is cited");
    check (m1->sources.contains ("pdf-teoria-elementar-da-musica-ricordi-osvaldo-lacerda"),
           "elementary theory source (Lacerda) is cited");
    check (m1->sources.contains (
               "pdf-p-classtruncatedtext-module-lineclamped-85ulhh-style-max-lines5bohumil-med-teoria-da-musica-5-edicao-p"),
           "music theory source (Bohumil Med) is cited");
    check (m1->sources.contains (
               "pdf-manual-de-regulagem-e-manutenao-em-guitarra-contrabaixos-e-violoes-mozart-carvalho"),
           "instrument setup source (Mozart Carvalho) is cited");

    // Pattern and reference players (REQ-007).
    check (m1->practice.patternId == "PTN-R-PALM", "module 1 cites PTN-R-PALM");
    check (m1->practice.guitarists.size() >= 1, "module 1 cites at least one guitarist link");

    // The gate is a playable chord progression (REQ-009, REQ-015).
    bool hasGate = false;
    for (const auto& e : m1->exercises)
        if (e.isGate)
        {
            hasGate = true;
            check (e.chordProgression.size() == 4, "gate progression has four chords");
            check (e.chordProgression.front() == std::vector<int> ({ 0, 4, 7 }),
                   "gate opens on C major");
        }
    check (hasGate, "module 1 has a gate exercise");
    check (m1->exercises.size() == 30, "module 1 lists EX-1.A.1..EX-1.I.3 plus the gate");

    // EX-1.A.1 is the learning quiz (Questionario_m1), answered one at a time.
    check (m1->exercises.front().isQuiz(), "EX-1.A.1 is a multiple-choice quiz");
    check (m1->exercises.front().quiz.size() == 7, "the quiz has seven questions");
    for (const auto& q : m1->exercises.front().quiz)
        check (q.correctIndex >= 0 && q.correctIndex < q.options.size(),
               "every quiz question has a valid answer key");
    check (m1->exercises.front().lessonId == "A", "the quiz belongs to topic A");

    // Every topic A..I is served by at least one exercise (REQ-022).
    juce::StringArray coveredTopics;
    for (const auto& e : m1->exercises)
        if (e.lessonId.isNotEmpty() && ! coveredTopics.contains (e.lessonId))
            coveredTopics.add (e.lessonId);
    for (const auto& topic : { "A", "B", "C", "D", "E", "F", "G", "H", "I" })
        check (coveredTopics.contains (topic),
               juce::String ("topic ") + topic + " has at least one exercise (REQ-022)");

    // REQ-022 asks for a *playable* exercise per topic, not only a questionnaire:
    // each topic must own an exercise the app can verify (quiz or playable spec).
    juce::StringArray playableTopics;
    for (const auto& e : m1->exercises)
    {
        const bool playable = e.isQuiz() || ! e.targets.empty() || ! e.chordPitchClasses.empty()
                                || ! e.chordProgression.empty();
        if (playable && e.lessonId.isNotEmpty() && ! playableTopics.contains (e.lessonId))
            playableTopics.add (e.lessonId);
    }
    for (const auto& topic : { "A", "B", "C", "D", "E", "F", "G", "H", "I" })
        check (playableTopics.contains (topic),
               juce::String ("topic ") + topic + " has at least one executable exercise (REQ-022)");

    // Every exercise is tied to a topic so the right panel follows the left.
    for (const auto& e : m1->exercises)
        check (e.lessonId.isNotEmpty(), "exercise " + e.id + " is tied to a topic");

    // The detailed explanation backing topic A (the full text of the apostila).
    const auto& topicA = m1->lessons.front();
    check (! topicA.detail.empty(), "topic A carries a detailed explanation");
    bool hasTable = false;
    for (const auto& item : topicA.detail)
        if (item.kind == cursomusica::ContentKind::table)
            hasTable = true;
    check (hasTable, "topic A renders at least one table");

    // The client asked for at least five "pages" of explanation on every topic
    // A..I, and at least three exercises per topic. A page is a fixed amount of
    // body text (content::charsPerPage); both rules are enforced here so the
    // central panel really teaches each subject.
    auto detailChars = [] (const cursomusica::LessonBlock& topic)
    {
        int total = 0;
        for (const auto& item : topic.detail)
        {
            total += item.text.length();
            for (const auto& cell : item.columns)
                total += cell.length();
            for (const auto& row : item.rows)
                for (const auto& cell : row)
                    total += cell.length();
        }
        return total;
    };

    for (const auto& topic : m1->lessons)
    {
        const int chars = detailChars (topic);
        check (chars >= cursomusica::content::minTopicChars,
               juce::String ("topic ") + topic.id + " has at least "
                   + juce::String (cursomusica::content::minPages)
                   + " pages of explanation (" + juce::String (chars) + " chars)");

        int count = 0;
        for (const auto& e : m1->exercises)
            if (e.lessonId == topic.id)
                ++count;
        check (count >= 3, juce::String ("topic ") + topic.id
                               + " has at least three exercises (" + juce::String (count) + ")");
    }

    // The client asked that module 1 not use the BPM target (it is only
    // meaningful from module 2 on): the header then prints a dash. Later
    // modules keep the tempo, so the flag defaults to true.
    check (! m1->usesTempo, "module 1 does not use a BPM target (client)");
    for (const auto& m : modules)
        if (m.number > 1)
            check (m.usesTempo, "modules 2..20 still use a BPM target");

    // The catalog shape is checked generically (see checkModuleCatalogShape):
    // it holds for any set of implemented Etapas, so the parallel module
    // branches do not conflict (AGENTS.md §4.1).
    checkModuleCatalogShape (modules);

    // The client asked the graphical material (fretboard, CAGED shapes, rhythm
    // figures) to be shown as images instead of text art. Every diagram named by
    // the content must be embedded in the binary (see tools/make_diagrams.py).
    check (content::diagramNames().size() >= 19, "the build embeds the course diagrams");
    for (const auto& topic : m1->lessons)
        for (const auto& item : topic.detail)
            if (item.kind == cursomusica::ContentKind::image)
                check (content::diagramExists (item.imageName),
                       juce::String ("topic ") + topic.id + " references the diagram '"
                           + item.imageName + "'");

    // The client asked the exercise ids to carry the module and the topic:
    // EX-1.<topico>.<n> (e.g. EX-1.A.1, EX-1.E.1), numbered per topic.
    for (const auto& topic : m1->lessons)
    {
        const auto prefix = juce::String ("EX-1.") + topic.id + ".";
        int expected = 0;
        for (const auto& e : m1->exercises)
            if (e.lessonId == topic.id && ! e.isGate)
            {
                ++expected;
                check (e.id.startsWith (prefix),
                       juce::String ("exercise ") + e.id + " of topic " + topic.id
                           + " follows EX-1.<topico>.<n>");
                check (e.id == prefix + juce::String (expected),
                       juce::String ("exercise ids of topic ") + topic.id
                           + " are numbered in order (" + e.id + ")");
            }
    }
}

namespace
{
    // Hermetic storage for the tests: a throwaway settings file, never the real
    // one of the machine running the suite.
    std::unique_ptr<juce::PropertiesFile> makeTempSettings()
    {
        auto file = juce::File::getSpecialLocation (juce::File::tempDirectory)
                        .getNonexistentChildFile ("cursomusica-test", ".settings", false);

        juce::PropertiesFile::Options options;
        options.applicationName = "CursoMusicaTest";
        options.filenameSuffix = ".settings";
        options.folderName = "CursoMusicaTest";
        options.storageFormat = juce::PropertiesFile::storeAsXML;

        return std::make_unique<juce::PropertiesFile> (file, options);
    }

    juce::File makeTempBootstrapFile()
    {
        return juce::File::getSpecialLocation (juce::File::tempDirectory)
                   .getNonexistentChildFile ("cursomusica-bootstrap", ".bootstrap", false);
    }
}

// Central schema (docs/DATA-MODEL.md, ADR 0010). The unit part always runs; the
// integration part runs only when a real database is reachable.
void testProgressDatabase()
{
    std::cout << "ProgressDatabase (schema v2)\n";
    using namespace cursomusica::data;

    const PostgresConfig defaults;
    check (defaults.port == "5432", "default PostgreSQL port is 5432");
    check (defaults.schema == "curso-musica", "default schema is curso-musica");

    const auto config = PostgresConfig::fromEnvironment();
    check (config.port.isNotEmpty(), "the environment resolves a port");

    ProgressDatabase database;

    if (! ProgressDatabase::isCompiledIn())
    {
        // Local-only build: every call must be a safe no-op, never a crash.
        check (! database.connect (config), "connect is a no-op without libpq");
        check (database.loadHighestPassed ("aluno") == 0, "load returns 0 without libpq");
        check (database.loadAccounts().empty(), "no account is read without libpq");
        check (! database.ensureSchema(), "ensureSchema is a no-op without libpq");
        std::cout << "  (built without libpq: local-only path verified)\n";
        return;
    }

    // A server that cannot exist: the port is closed and nobody listens. The
    // offline path must fail loudly and never pretend to have data.
    PostgresConfig unreachable;
    unreachable.host = "127.0.0.1";
    unreachable.port = "1";
    unreachable.user = "ninguem";
    unreachable.dbname = "nada";

    check (! database.connect (unreachable), "an unreachable server fails to connect");
    check (! database.isConnected(), "the connection state is not faked");
    check (database.lastError().isNotEmpty(), "a failed connection reports why");
    check (database.loadHighestPassed ("aluno") == 0, "load returns 0 when offline");
    check (database.loadAccounts().empty(), "no account is invented when offline");
    check (! database.saveAccount (AccountRecord {}), "a write fails when offline");

    if (! config.isEnabled())
    {
        std::cout << "  (no server configured: offline path verified)\n";
        return;
    }

    if (! database.connect (config))
    {
        check (! database.isConnected(), "not connected without a server");
        check (database.loadHighestPassed ("aluno") == 0, "load returns 0 when offline");
        check (database.lastError().isNotEmpty(), "an offline attempt reports an error");
        std::cout << "  (no PostgreSQL reachable: offline path verified)\n";
        return;
    }

    check (database.isConnected(), "connected to PostgreSQL");
    check (database.ensureSchema(), "schema and tables are created");
    check (database.ensureSchema(), "ensureSchema is idempotent");

    // A throwaway student, unique per run, so the test never disturbs real data.
    const auto suffix = juce::String (juce::Time::currentTimeMillis()).substring (3);
    const auto student = "qa" + suffix;

    AccountRecord account;
    account.username = student;
    account.displayName = "QA " + suffix;
    account.salt = "c2FsdA==";
    account.iterations = 1000;
    account.hash = "aGFzaA==";

    check (database.saveAccount (account), "an account is saved");

    bool found = false;
    for (const auto& loaded : database.loadAccounts())
        if (loaded.username == student)
        {
            found = true;
            check (loaded.salt == account.salt && loaded.hash == account.hash,
                   "salt and digest round-trip");
        }

    check (found, "the account is read back");

    // The highest passed module is derived from the attempts (the view), so the
    // same fact is never stored twice.
    check (database.loadHighestPassed (student) == 0, "a fresh student has no progress");
    check (database.recordModuleAttempt (student, 1, true), "a passed gate is appended");
    check (database.recordModuleAttempt (student, 2, true), "a second gate is appended");
    check (database.loadHighestPassed (student) == 2, "the view derives the highest module");
    check (database.recordModuleAttempt (student, 3, false), "a failed attempt is appended too");
    check (database.loadHighestPassed (student) == 2, "a failure does not advance");

    check (database.saveExerciseResult (student, "EX-1.A.1", 80), "exercise accuracy is saved");
    check (database.saveExerciseResult (student, "EX-1.A.1", 95), "a later attempt replaces it");

    auto results = database.loadExerciseResults (student);
    check (results.size() == 1, "only the last percentage per exercise is kept");
    check (! results.empty() && results[0].second == 95, "the last percentage is what stays");

    check (database.saveSetting ("tuner/referenceHz", "442.0"), "a preference is saved");
    check (database.loadSetting ("tuner/referenceHz") == "442.0", "the preference is read back");

    // The original settings file, kept as bytes so the migration can be undone.
    const juce::String xml = "<PROPERTIES><VALUE name=\"x\" val=\"1\"/></PROPERTIES>";
    juce::MemoryBlock payload (xml.toRawUTF8(), xml.getNumBytesAsUTF8());
    check (database.saveSnapshot (payload, "test"), "the snapshot is stored as bytes");
    const auto restored = database.loadLatestSnapshot();
    check (restored == payload, "the snapshot comes back byte for byte");

    check (database.clearProgress (student), "clearProgress wipes the progress");
    check (database.loadHighestPassed (student) == 0, "the derived record is gone");
    check (database.loadExerciseResults (student).empty(), "no exercise result survives the wipe");

    check (database.removeAccount (student), "the account is removed");
    check (database.clearProgress (student), "clearing an already empty record is fine");

    std::cout << "  (integration against PostgreSQL verified)\n";
}

// The progress store keeps the values in memory and hands them to the store.
void testProgressStore()
{
    std::cout << "ProgressStore\n";
    using namespace cursomusica::course;
    using namespace cursomusica::data;

    auto properties = makeTempSettings();
    const auto path = properties->getFile();

    {
        LocalDataStore store (*properties);
        ProgressStore progress (store);
        progress.setUnlockAll (false);

        check (! progress.isModuleUnlocked (2), "module 2 starts locked");

        progress.recordGateResult (1, true);
        check (progress.getHighestPassedModule() == 1, "passing module 1 is recorded");
        check (progress.isModuleUnlocked (2), "passing module 1 unlocks module 2");
        check (! progress.isModuleUnlocked (3), "module 3 stays locked");

        progress.recordGateResult (2, false);
        check (progress.getHighestPassedModule() == 1, "a failure does not advance");
        progress.recordGateResult (1, true);
        check (progress.getHighestPassedModule() == 1, "re-passing does not regress");

        check (progress.getExerciseAccuracy ("never-attempted") == -1,
               "an exercise never attempted has no stored percentage");

        progress.recordExerciseResult ("gate-1", 80.4);
        check (progress.getExerciseAccuracy ("gate-1") == 80,
               "the last accuracy is stored (rounded)");

        progress.recordExerciseResult ("gate-1", 130.0);
        check (progress.getExerciseAccuracy ("gate-1") == 100,
               "the stored percentage is clamped to 100");

        progress.recordExerciseResult ("gate-9", 55.0);

        check (progress.getRemoteStatus().contains ("local"),
               "the status names the local store");
    }

    // A new instance over the same file sees the same record: the persistence is
    // real, not just the in-memory cache.
    {
        auto reopenedProperties = std::make_unique<juce::PropertiesFile> (
            path, juce::PropertiesFile::Options {});
        LocalDataStore store (*reopenedProperties);
        ProgressStore reopened (store);

        check (reopened.getHighestPassedModule() == 1, "progress survives a restart");
        check (reopened.getExerciseAccuracy ("gate-9") == 55,
               "the per-exercise percentage survives a restart");

        reopened.reset();
        check (reopened.getHighestPassedModule() == 0, "reset clears the record");
        check (reopened.getExerciseAccuracy ("gate-9") == -1,
               "reset clears the per-exercise percentages too");
    }
}

void testBootstrap()
{
    std::cout << "Bootstrap (connection + session)\n";
    using namespace cursomusica::data;

    const auto file = makeTempBootstrapFile();
    file.deleteFile();

    {
        Bootstrap bootstrap (file);

        check (! bootstrap.usesPostgres(), "a fresh bootstrap stays local");
        check (! bootstrap.getDatabaseConfig().isEnabled(), "no server is configured");

        PostgresConfig config;
        config.host = "db.example";
        config.port = "5433";
        config.user = "cursomusica";
        config.dbname = "curso-musica";
        config.schema = "curso-musica";

        bootstrap.setDatabaseConfig (config);
        bootstrap.setUsesPostgres (true);

        check (bootstrap.usesPostgres(), "the database mode is remembered");
        check (bootstrap.getDatabaseConfig().host == "db.example", "the host round-trips");
        check (bootstrap.getDatabaseConfig().port == "5433", "the port round-trips");
        check (bootstrap.getDatabaseConfig().schema == "curso-musica", "the schema round-trips");

        bootstrap.setLastUsername ("Aluno");
        bootstrap.setCurrentUsername ("aluno");

        // The password is never written (docs/SECURITY.md).
        const auto text = file.loadFileAsString();
        check (! text.contains ("PGPASSWORD"), "the bootstrap never mentions the password");
        check (! text.contains ("password"), "no password key is stored");
    }

    {
        Bootstrap reopened (file);
        check (reopened.usesPostgres(), "the mode survives a restart");
        check (reopened.getLastUsername() == "Aluno", "the last user survives a restart");
        check (reopened.getCurrentUsername() == "aluno", "the session survives a restart");

        reopened.setCurrentUsername ({});
        check (reopened.getCurrentUsername().isEmpty(), "signing out clears the session");
    }

    file.deleteFile();
}

void testExerciseFilter()
{
    std::cout << "ExerciseFilter (topic -> exercises)\n";
    using namespace cursomusica;
    using namespace cursomusica::course;

    const auto* m1 = ModuleCatalog::findModule (1);
    check (m1 != nullptr, "module 1 is available");
    if (m1 == nullptr)
        return;

    // The scenario from the client: a module without content has no exercises,
    // so filtering another module's topic against it returns nothing. Filtering
    // the same topic against module 1 must list its exercises. The placeholder
    // is found dynamically so the parallel module branches do not conflict.
    const CourseModule* placeholder = nullptr;
    for (const auto& m : ModuleCatalog::getModules())
        if (! m.implemented)
        {
            placeholder = &m;
            break;
        }

    const juce::String topicC = "C";
    const auto inM1 = exercisesForTopic (*m1, topicC);

    check (! inM1.empty(), "module 1's topic C has exercises");
    if (placeholder != nullptr)
        check (exercisesForTopic (*placeholder, topicC).empty(),
               "a placeholder module has no exercises for topic C");

    // Every returned index really belongs to the topic, and none is missed.
    int totalC = 0;
    for (const auto& e : m1->exercises)
        if (e.lessonId == topicC)
            ++totalC;

    check ((int) inM1.size() == totalC, "every topic C exercise is returned");
    for (int index : inM1)
        check (m1->exercises[(size_t) index].lessonId == topicC,
               "a returned exercise belongs to topic C");

    // An empty filter means "all exercises of the module" (the all-topics link).
    check ((int) exercisesForTopic (*m1, {}).size() == (int) m1->exercises.size(),
           "an empty filter lists the whole module");
}

void testSharedSettings()
{
    std::cout << "AppSettings (single shared properties file)\n";
    using cursomusica::data::AppSettings;

    auto& settings = AppSettings::get();
    check (&settings == &AppSettings::get(),
           "every caller gets the same shared instance");

    // The shutdown bug: two components each held their own PropertiesFile over
    // this file, and the one that saved last rewrote the whole map, dropping the
    // other's keys (the course progress among them). Writing both through the
    // shared instance must keep both on disk.
    settings.setValue ("test/component-a", "progress");
    settings.saveIfNeeded();
    settings.setValue ("test/component-b", "plugins");
    settings.saveIfNeeded();

    const auto text = settings.getFile().loadFileAsString();
    check (text.contains ("test/component-a"),
           "the first component's key survives the second component's save");
    check (text.contains ("test/component-b"),
           "the second component's key is written too");

    settings.removeValue ("test/component-a");
    settings.removeValue ("test/component-b");
    settings.saveIfNeeded();
}

void testPluginSearchPaths()
{
    std::cout << "PluginSearchPaths\n";
    using cursomusica::PluginSearchPaths;

    PluginSearchPaths paths;
    check (paths.isEmpty(), "a new list is empty");

    check (paths.add ("C:/VST3"), "a folder is added");
    check (paths.add ("C:/VST3/Second"), "a second folder is added");
    check (paths.size() == 2, "both folders are kept");
    check (! paths.add ("  C:/VST3  "), "an entry is de-duplicated after trimming");
    check (! paths.add (""), "an empty entry is rejected");
    check (! paths.add ("   "), "a blank entry is rejected");
    check (paths.size() == 2, "rejected entries do not change the list");

    // Normalisation drops the trailing separator, so the same folder written two
    // ways is one entry.
    check (paths.add ("C:/VST3/Third/"), "a folder with a trailing separator is added");
    check (paths.size() == 3, "the normalised folder is stored once");
    check (! paths.add ("C:/VST3/Third"), "the normalised form is a duplicate");
    check (paths[2].endsWith ("Third"), "the stored entry has no trailing separator");

    // Serialisation round-trips through the properties file format.
    const auto serialised = paths.serialise();
    check (serialised.contains ("\n"), "entries are newline-separated");
    const auto restored = PluginSearchPaths::deserialise (serialised);
    check (restored.size() == 3, "deserialise restores every entry");
    check (restored[0] == paths[0] && restored[2] == paths[2], "deserialise preserves order and text");

    check (paths.remove ("C:/VST3"), "an entry is removed");
    check (paths.size() == 2, "removing drops exactly one entry");
    check (! paths.remove ("C:/VST3"), "removing a missing entry reports failure");

    // A stale entry stays in the list but is not searched.
    check (paths.resolveExisting().getNumPaths() == 0, "non-existent folders are not searched");

    paths.clear();
    check (paths.isEmpty(), "clear empties the list");

    // The list is capped, so a runaway config cannot grow without bound.
    PluginSearchPaths capped;
    for (int i = 0; i < PluginSearchPaths::maxEntries; ++i)
        capped.add ("C:/Plugins/" + juce::String (i));
    check (capped.size() == PluginSearchPaths::maxEntries, "the list fills up to the cap");
    check (! capped.add ("C:/Plugins/overflow"), "an entry past the cap is rejected");

    PluginSearchPaths fromArray;
    fromArray.setFromArray ({ "C:/A", "", "C:/A", "C:/B" });
    check (fromArray.size() == 2, "setFromArray drops blanks and duplicates");

    // Regression (client bug 2026-11-16): the scan walked the whole computer
    // because it always added the format's default locations on top of the
    // selected folders. Once a configured folder exists, it must be the *only*
    // thing searched; the defaults apply only when nothing is configured.
    const auto existingFolder = juce::File::getSpecialLocation (juce::File::tempDirectory);
    const auto missingFolder = existingFolder.getChildFile ("cursomusica_pasta_inexistente_xyz");

    juce::FileSearchPath defaults;
    defaults.add (existingFolder.getChildFile ("vst3_defaults"));

    PluginSearchPaths onlyStale;
    onlyStale.add (missingFolder.getFullPathName());
    check (onlyStale.resolveExisting().getNumPaths() == 0, "a stale entry is not searched");
    check (onlyStale.resolveScanFolders (defaults).getNumPaths() == defaults.getNumPaths(),
           "with no usable folder the scan falls back to the default locations");

    PluginSearchPaths configured;
    configured.add (existingFolder.getFullPathName());
    const auto scan = configured.resolveScanFolders (defaults);
    check (scan.getNumPaths() == 1, "a configured folder replaces the default locations");
    check (scan[0] == existingFolder, "the scan searches the configured folder");
    bool defaultPresent = false;
    for (int i = 0; i < scan.getNumPaths(); ++i)
        if (scan[i] == defaults[0])
            defaultPresent = true;
    check (! defaultPresent, "the default locations are not searched once a folder is configured");

    PluginSearchPaths mixed;
    mixed.add (missingFolder.getFullPathName());
    mixed.add (existingFolder.getFullPathName());
    check (mixed.resolveScanFolders (defaults).getNumPaths() == 1,
           "only the folders that exist are searched");
}

// The device chosen in Settings must survive a restart, or the tuner listens to
// the wrong input (client bug 2026-11-17).
void testDeviceSettings()
{
    std::cout << "DeviceSettings\n";
    using namespace cursomusica::audio;

    // A full selection survives a round trip.
    DeviceSelection original;
    original.deviceType = "Windows Audio";
    original.inputDeviceName = "Microfone USB";
    original.outputDeviceName = "Alto-falantes";
    original.sampleRate = 48000.0;
    original.bufferSize = 128;

    const auto restored = parseDeviceSelection (serialiseDeviceSelection (original));
    check (restored.deviceType == original.deviceType, "the device type survives the round trip");
    check (restored.inputDeviceName == original.inputDeviceName, "the input device survives");
    check (restored.outputDeviceName == original.outputDeviceName, "the output device survives");
    check (std::abs (restored.sampleRate - original.sampleRate) < 1.0e-6, "the sample rate survives");
    check (restored.bufferSize == original.bufferSize, "the buffer size survives");

    // The Settings→tuner bug: with nothing saved the engine must fall back to a
    // scan instead of silently reopening the wrong device.
    check (parseDeviceSelection ({}).isEmpty(), "empty text yields an empty selection");
    check (parseDeviceSelection ("not xml at all").isEmpty(), "corrupt text yields an empty selection");
    check (parseDeviceSelection ("<OTHER/>").isEmpty(), "a foreign root element is rejected");
    check (serialiseDeviceSelection ({}).isNotEmpty(), "even an empty selection serialises");

    // Availability: the saved device must still be offered by the backend.
    const juce::StringArray ins { "Microfone USB", "Linha" };
    const juce::StringArray outs { "Alto-falantes", "Fones" };

    check (deviceSelectionIsAvailable (original, "Windows Audio", ins, outs),
           "a device the backend still offers is available");
    check (! deviceSelectionIsAvailable (original, "ASIO", ins, outs),
           "the same device under another backend is not available");
    check (! deviceSelectionIsAvailable (original, "Windows Audio", ins, { "Fones" }),
           "an unplugged output makes the saved selection unavailable");
    check (! deviceSelectionIsAvailable ({}, "Windows Audio", ins, outs),
           "an empty selection is never available");

    DeviceSelection caseInsensitive = original;
    caseInsensitive.inputDeviceName = "microfone usb";
    check (deviceSelectionIsAvailable (caseInsensitive, "Windows Audio", ins, outs),
           "device names are matched case-insensitively");

    DeviceSelection inputOnly = original;
    inputOnly.outputDeviceName.clear();
    check (deviceSelectionIsAvailable (inputOnly, "Windows Audio", ins, {}),
           "an input-only selection does not need an output");
}

// The scan stores the .vst3 bundle path while the running instance reports the
// inner binary path, so createIdentifierString() differs between the two; the
// stable key (format + name + unique id) is what makes the two agree.
void testPluginChainModel()
{
    std::cout << "PluginChainModel\n";
    using cursomusica::audio::pluginchain::selectableIndices;
    using cursomusica::audio::pluginchain::stableKey;

    // Same plugin, two paths: scanned description vs running instance.
    const auto scannedKey = stableKey ("VST3", "CursoMusica Test Plugin", 96035362, 0);
    const auto instanceKey = stableKey ("VST3", "CursoMusica Test Plugin", 96035362, 0);
    check (scannedKey == instanceKey,
           "the stable key ignores the path, so scan and instance agree");

    const std::vector<juce::String> available {
        stableKey ("VST3", "Amp", 111, 0),
        stableKey ("VST3", "CursoMusica Test Plugin", 96035362, 0),
        stableKey ("VST3", "Reverb", 222, 0),
    };

    // Nothing chained: every plugin is offered.
    check (selectableIndices (available, {}).size() == 3,
           "with an empty chain every plugin is selectable");

    // One chained: it leaves the upper panel, the others stay, order preserved.
    const auto afterAdd = selectableIndices (available, { instanceKey });
    check (afterAdd.size() == 2, "the chained plugin leaves the upper panel");
    check (afterAdd[0] == 0 && afterAdd[1] == 2, "the remaining plugins keep their order");

    // Removing it puts it back.
    check (selectableIndices (available, {}).size() == 3,
           "removing the plugin from the chain offers it again");

    // Blank keys (a description with no identity) are never offered.
    check (selectableIndices ({ "", "x" }, {}).size() == 1,
           "a blank key is not selectable");
}

// Regression for the crash that closed the app when any topic of modules 2..10
// was opened (client bug 2026-11-16): the central pane kept two parallel arrays
// for the "Ouvir exemplo" buttons — the rectangles and the notes each plays —
// and grew only the first one, so writing the notes list ran past its end and
// corrupted the heap. ensurePairedSlots keeps them the same length.
void testPairedSlots()
{
    std::cout << "PairedSlots (audio button bookkeeping)\n";
    using cursomusica::ui::ensurePairedSlots;

    std::vector<int> slots;
    std::vector<std::vector<int>> payloads;

    ensurePairedSlots (slots, payloads, 0);
    check (slots.size() == 1 && payloads.size() == 1,
           "the first button grows both lists to one slot");

    // The old code only grew `slots`; indexing payloads[3] would then be
    // out of bounds. Both must reach the requested index together.
    ensurePairedSlots (slots, payloads, 3);
    check (slots.size() == 4, "the rectangle list reaches the requested index");
    check (payloads.size() == 4, "the notes list reaches the requested index too");
    check (payloads[3].empty(), "a freshly grown notes slot is empty, not garbage");

    // Writing at the last valid index of both lists is now safe.
    payloads[3] = { 60, 64, 67 };
    check (payloads[3].size() == 3, "the notes of the last button can be stored");

    // A later, smaller index must not shrink the lists (they are indexed by the
    // paint order, which can revisit an earlier button).
    ensurePairedSlots (slots, payloads, 1);
    check (slots.size() == 4 && payloads.size() == 4, "an earlier index does not shrink the lists");
}

// The tuner's signal path in isolation: the YIN detector must turn a known tone
// into the matching frequency and must report nothing for silence. This is the
// half of the "tuner shows no signal" bug that lives outside the audio device:
// even with the callback registered, a detector that never locks would leave the
// needle at "no signal".
void testPitchDetector()
{
    std::cout << "PitchDetector (tuner signal path)\n";

    constexpr double sampleRate = 48000.0;

    auto tone = [] (double frequency, double rate, int samples)
    {
        std::vector<float> data ((size_t) samples);
        for (int i = 0; i < samples; ++i)
            data[(size_t) i] = (float) (0.5 * std::sin (2.0 * juce::MathConstants<double>::pi
                                                        * frequency * (double) i / rate));
        return data;
    };

    cursomusica::PitchDetector detector;
    detector.prepare (sampleRate);

    const auto a2 = tone (110.0, sampleRate, 8192);
    float detected = 0.0f;
    for (int offset = 0; offset + 1024 <= (int) a2.size(); offset += 1024)
        detected = detector.processBlock (a2.data() + offset, 1024);

    check (detected > 0.0f, "a played tone is detected (not silence)");
    check (std::abs (detected - 110.0f) < 2.0f,
           "A2 (110 Hz) is reported within 2 Hz, got " + juce::String (detected, 1) + " Hz");

    const auto e4 = tone (329.63, sampleRate, 8192);
    for (int offset = 0; offset + 1024 <= (int) e4.size(); offset += 1024)
        detected = detector.processBlock (e4.data() + offset, 1024);
    check (std::abs (detected - 329.63f) < 3.0f,
           "E4 (329.63 Hz) is reported within 3 Hz, got " + juce::String (detected, 1) + " Hz");

    // Silence must not be reported as a pitch (the "no signal" state).
    std::vector<float> silence (4096, 0.0f);
    float silentReading = 0.0f;
    for (int offset = 0; offset + 1024 <= (int) silence.size(); offset += 1024)
        silentReading = detector.processBlock (silence.data() + offset, 1024);
    check (silentReading <= 0.0f, "silence is reported as no pitch (0 Hz)");
}

// Interval theory (module 2): the mapping between semitones and interval names
// is the single source of truth for the lesson text, the quizzes and the
// detector-based exercises, so it is checked here.
void testIntervals()
{
    std::cout << "Intervals\n";
    using namespace cursomusica::course;

    check (intervalShortName (0) == "1J", "0 semitons is a perfect unison");
    check (describeInterval (3).name == juce::String::fromUTF8 ("terça menor"),
           "3 semitons is a minor third");
    check (describeInterval (4).name == juce::String::fromUTF8 ("terça maior"),
           "4 semitons is a major third");
    check (intervalShortName (5) == "4J", "5 semitones is a perfect fourth");
    check (intervalShortName (6) == "4A", "6 semitones is an augmented fourth (tritone)");
    check (intervalShortName (7) == "5J", "7 semitones is a perfect fifth");
    check (intervalShortName (11) == "7M", "11 semitones is a major seventh");
    check (intervalShortName (12) == "8J", "12 semitones is a perfect octave");

    check (describeInterval (7).perfect, "the fifth is a perfect interval");
    check (describeInterval (4).major, "the major third is major");
    check (describeInterval (3).minor, "the minor third is minor");
    check (describeInterval (6).augmented, "the tritone reads as augmented");
    check (! describeInterval (7).major, "the fifth is not major");

    // Just intervals have no major/minor form.
    for (int s : { 0, 5, 7, 12 })
        check (describeInterval (s).perfect, "perfect interval at " + juce::String (s));

    check (semitonesBetween (60, 64) == 4, "C4 to E4 is 4 semitones");
    check (semitonesBetween (64, 60) == 4, "the distance is absolute");

    const auto frame = mobileFrame (0);   // C
    check (frame.size() == 13, "the movable frame lists 0..12 semitones");
    check (frame[0].noteName == "C", "frame row 0 from C is C");
    check (frame[4].noteName == "E", "4 semitones from C is E (major third)");
    check (frame[7].noteName == "G", "7 semitones from C is G (perfect fifth)");
    check (frame[12].noteName == "C", "12 semitones from C is C again");
    check (frame[4].interval == juce::String::fromUTF8 ("terça maior"),
           "frame row 4 names the major third");

    // The frame is movable: from G the same distances land on transposed notes.
    const auto fromG = mobileFrame (7);
    check (fromG[4].noteName == "B", "4 semitones from G is B");
    check (fromG[7].noteName == "D", "7 semitones from G is D");

    check (isConsonant (7), "the fifth is consonant");
    check (isConsonant (4), "the major third is consonant");
    check (! isConsonant (6), "the tritone is not consonant");
    check (! isConsonant (11), "the major seventh is not consonant");
}

// The interval recogniser: the app verifies the distance the instrument
// produced, not absolute pitches, so any position on the neck passes.
void testIntervalEvaluation()
{
    std::cout << "IntervalEvaluation\n";
    using namespace cursomusica::course;

    auto note = [] (int midi) { return NoteEvent { 0.0, midi, 0.0f }; };

    evaluator::IntervalSpec majorThird;
    majorThird.semitones = 4;
    majorThird.repeats = 3;

    // C4->E4, D4->F#4, G3->B3: three major thirds, different positions.
    std::vector<NoteEvent> correct { note (60), note (64), note (62), note (66), note (55), note (59) };
    auto r = evaluator::evaluateIntervals (majorThird, correct);
    check (r.matched == 3, "three major thirds are recognised");
    check (r.passed, "three of three passes the 90% gate");

    // A wrong distance (minor third) does not count.
    std::vector<NoteEvent> wrong { note (60), note (63) };
    auto rWrong = evaluator::evaluateIntervals (majorThird, wrong);
    check (rWrong.matched == 0, "a minor third does not count as a major third");
    check (! rWrong.passed, "a wrong interval fails the gate");

    // Descending intervals do not count when only ascending is accepted.
    std::vector<NoteEvent> descending { note (64), note (60) };
    check (evaluator::evaluateIntervals (majorThird, descending).matched == 0,
           "a descending interval does not count when only ascending is asked");

    // An out-of-tune note is rejected by the cents tolerance.
    NoteEvent detuned { 0.0, 64, 60.0f };
    std::vector<NoteEvent> offPitch { note (60), detuned };
    check (evaluator::evaluateIntervals (majorThird, offPitch).matched == 0,
           "a note far from the tempered pitch is rejected");

    // Two correct executions of two asked: 100%; one of two: 50%.
    evaluator::IntervalSpec twice = majorThird;
    twice.repeats = 2;
    std::vector<NoteEvent> two { note (60), note (64), note (62), note (66) };
    check (evaluator::evaluateIntervals (twice, two).matched == 2, "two thirds recognised");
    std::vector<NoteEvent> one { note (60), note (64) };
    auto rOne = evaluator::evaluateIntervals (twice, one);
    check (rOne.matched == 1, "one third recognised");
    checkClose (rOne.accuracy, 0.5, 1e-9, "one of two is 50%");
    check (! rOne.passed, "one of two fails the gate");

    // No notes at all: never passes.
    check (! evaluator::evaluateIntervals (majorThird, {}).passed, "an empty attempt fails");

    // An interval exercise does not gate on the metronome grid (client asked
    // only to identify the interval, at any tempo).
    cursomusica::Exercise intervalEx;
    intervalEx.interval = twice;
    intervalEx.usesGrid = false;
    PracticeSession session;
    session.start (intervalEx, 64, 0.76f);
    session.consume (two);
    session.finish();
    check (session.getState().passed, "an interval exercise passes without the grid gate");
}

// Rest notes and tensions (REQ-011, REQ-012): classify each played note against
// the harmonic context. Chord tones and scale tones rest; a solicited tension is
// accepted; a note outside the context is an error unless it is a chromatic
// passing tone that resolves on the next accepted note.
void testHarmonyLibrary()
{
    std::cout << "Harmony library\n";
    using namespace cursomusica;
    using namespace cursomusica::course;

    // Doc §2.1: 31 cadences, C01..C31, each with a family and chords.
    check (harmony::cadences().size() == 31, "the catalogue lists the 31 cadences");
    for (int i = 1; i <= 31; ++i)
    {
        const auto code = "C" + juce::String (i).paddedLeft ('0', 2);
        const auto* found = harmony::findCadence (code);
        check (found != nullptr, "cadence " + code + " exists");
        if (found == nullptr)
            continue;

        check (! found->chords.empty(), "cadence " + code + " declares chords");
        check (found->family.startsWith ("F"), "cadence " + code + " belongs to a family");
        check (found->name.isNotEmpty() && found->degrees.isNotEmpty(),
               "cadence " + code + " names its degrees");
        for (const auto& chord : found->chords)
            check (! chord.pitchClasses.empty() && chord.pitchClasses.size() <= 5,
                   "cadence " + code + " chord " + chord.label + " has 3..5 tones");
    }

    // Doc §3: 20 backing models, H1..H20, each with chords.
    check (harmony::models().size() == 20, "the catalogue lists the 20 backing models");
    for (int i = 1; i <= 20; ++i)
    {
        const auto code = "H" + juce::String (i);
        const auto* found = harmony::findModel (code);
        check (found != nullptr, "backing model " + code + " exists");
        if (found == nullptr)
            continue;

        check (! found->chords.empty(), "backing model " + code + " declares chords");
        check (found->name.isNotEmpty(), "backing model " + code + " has a name");
        for (const auto& chord : found->chords)
            check (! chord.pitchClasses.empty(), "model " + code + " chord has tones");
    }

    // The blues models are twelve bars (doc: "blues de 12 compassos").
    for (auto code : { "H12", "H13", "H14" })
        if (auto* model = harmony::findModel (code))
            check ((int) model->chords.size() == 12,
                   juce::String (code) + " is a twelve-bar blues");

    // Doc §1.1: the seven harmonic levels, in order.
    check (harmony::levelCode (1) == "P1" && harmony::levelCode (7) == "P7",
           "the harmonic levels are coded P1..P7");
    for (int level = 1; level <= 7; ++level)
        check (harmony::levelName (level).isNotEmpty(),
               "harmonic level " + harmony::levelCode (level) + " has a name");
    check (harmony::levelName (0).isEmpty(), "there is no harmonic level 0");

    // Chord scales (doc: "Relação entre escalas e acordes").
    const auto* doric = harmony::findModel ("H1");   // Am7
    if (doric != nullptr)
    {
        const auto scale = harmony::chordScaleFor (doric->chords.front());
        check (scale == std::vector<int> { 0, 2, 4, 6, 7, 9, 11 },
               "m7 takes the dorian scale (A B C D E F# G)");
    }

    const auto* dominant = harmony::findModel ("H3");  // E7#9
    if (dominant != nullptr)
    {
        const auto scale = harmony::chordScaleFor (dominant->chords.front());
        check (std::find (scale.begin(), scale.end(), 2) != scale.end(),
               "the dominant scale of E7 contains D (the flat seventh)");
        check (std::find (scale.begin(), scale.end(), 8) != scale.end(),
               "the dominant scale of E7 contains G# (the major third)");
    }

    // A model becomes a form: one bar per chord, looping.
    const auto* h4 = harmony::findModel ("H4");   // Dm7 - G7
    check (h4 != nullptr, "H4 (two-chord vamp) exists");
    if (h4 != nullptr)
    {
        const auto timeline = harmony::timelineFor (*h4);
        check ((int) timeline.size() == 2, "H4 becomes a two-segment form");
        check (harmony::totalBars (timeline) == 2, "H4 lasts two bars");

        const auto* first = harmony::segmentAtBar (timeline, 0);
        const auto* second = harmony::segmentAtBar (timeline, 1);
        const auto* third = harmony::segmentAtBar (timeline, 2);
        check (first != nullptr && first->context.chordPitchClasses
                   == std::vector<int> { 0, 2, 5, 9 },
               "bar 1 of H4 is Dm7");
        check (second != nullptr && second->context.chordPitchClasses
                   == std::vector<int> { 2, 5, 7, 11 },
               "bar 2 of H4 is G7");
        check (third != nullptr && third->context.chordPitchClasses
                   == std::vector<int> { 0, 2, 5, 9 },
               "the form loops back to Dm7 on bar 3");
    }

    // Every model's cadences (doc §3.1) exist in the catalogue.
    for (const auto& model : harmony::models())
    {
        const auto allowed = harmony::compatibleCadences (model.code);
        check (! allowed.empty(), "model " + model.code + " relates to cadences (doc 3.1)");
        for (const auto& code : allowed)
            check (harmony::findCadence (code) != nullptr,
                   "model " + model.code + " cites the catalogued cadence " + code);
    }
}

void testImprovisationTimeline()
{
    std::cout << "Improvisation over a form\n";
    using namespace cursomusica;
    using namespace cursomusica::course;

    const auto* h4 = harmony::findModel ("H4");   // Dm7 - G7
    check (h4 != nullptr, "H4 exists for the form test");
    if (h4 == nullptr)
        return;

    const auto timeline = harmony::timelineFor (*h4);

    // 120 BPM in 4/4: one bar is two seconds. Bar 1 is Dm7, bar 2 is G7.
    std::vector<NoteEvent> followsTheChanges {
        { 0.0, 62 }, { 0.5, 65 }, { 1.0, 69 }, { 1.5, 72 },    // D F A C over Dm7
        { 2.0, 67 }, { 2.5, 71 }, { 3.0, 74 }, { 3.5, 77 } };  // G B D F over G7
    const auto good = evaluateImprovisationOverTimeline (followsTheChanges, timeline, 120.0);
    check (good.total == 8, "every played note is graded");
    check (good.errors == 0, "following the changes produces no error");
    check (good.passed, "a phrase that follows the changes passes");

    // The same Dm7 phrase played over the G7 bar is not the same thing: those
    // notes are in the G scale, so the regression must be checked with notes
    // foreign to the chord in force (C#, G#, Eb over G7).
    std::vector<NoteEvent> ignoresTheChange {
        { 0.0, 62 }, { 0.5, 65 }, { 1.0, 69 }, { 1.5, 72 },    // D F A C over Dm7
        { 2.0, 61 }, { 2.5, 68 }, { 3.0, 63 }, { 3.5, 58 } };  // C# G# Eb Bb over G7
    const auto bad = evaluateImprovisationOverTimeline (ignoresTheChange, timeline, 120.0);
    check (bad.errors == 4, "notes foreign to the chord in force are errors");
    check (! bad.passed, "ignoring the change does not pass");

    // The bar the note falls in is what decides the context: the very same note
    // is accepted in one bar and rejected in the other.
    const std::vector<NoteEvent> fInBarOne { { 0.5, 65 } };    // F over Dm7 (minor 3rd)
    const std::vector<NoteEvent> fInBarTwo { { 2.5, 65 } };    // F over G7 (flat 7th, accepted)
    check (evaluateImprovisationOverTimeline (fInBarOne, timeline, 120.0).errors == 0,
           "F is a chord tone of Dm7");
    check (evaluateImprovisationOverTimeline (fInBarTwo, timeline, 120.0).errors == 0,
           "F is the flat seventh of G7");

    // The form loops, exactly like the bed: bar 3 is bar 1 again.
    const std::vector<NoteEvent> afterTheForm { { 4.5, 63 } };  // Eb over Dm7 (bar 3)
    check (evaluateImprovisationOverTimeline (afterTheForm, timeline, 120.0).errors == 1,
           "after the form ends the harmony starts over");

    // A single-chord model is still a form (P1): every bar is the same context.
    if (const auto* h1 = harmony::findModel ("H1"))
    {
        const auto vamp = harmony::timelineFor (*h1);
        const std::vector<NoteEvent> overTheVamp { { 0.0, 69 }, { 2.0, 72 }, { 4.0, 76 } };
        const auto result = evaluateImprovisationOverTimeline (overTheVamp, vamp, 120.0);
        check (result.errors == 0, "a one-chord vamp accepts its own chord tones anywhere");
        check (result.passed, "a one-chord vamp passes a phrase in its harmony");
    }

    // No form, no grading: an empty timeline cannot invent a context.
    const auto empty = evaluateImprovisationOverTimeline (followsTheChanges, {}, 120.0);
    check (empty.total == 0, "an empty form grades nothing");
}

void testRestNotes()
{
    std::cout << "RestNotes\n";
    using namespace cursomusica;

    // Am7 context: chord A C E G, scale A menor natural (A B C D E F G).
    course::RestNoteSpec spec;
    spec.chordPitchClasses = { 9, 0, 4, 7 };
    spec.scalePitchClasses = { 9, 11, 0, 2, 4, 5, 7 };

    check (course::classifyNote (9, spec) == course::NoteRole::rest, "A is a chord tone (rest)");
    check (course::classifyNote (0, spec) == course::NoteRole::rest, "C is a chord tone (rest)");
    check (course::classifyNote (11, spec) == course::NoteRole::rest, "B is a scale tone (rest)");
    check (course::classifyNote (2, spec) == course::NoteRole::rest, "D is a scale tone (rest)");
    check (course::classifyNote (8, spec) == course::NoteRole::error,
           "G# is outside Am7/A-menor: an unsolicited tension (error)");

    // Solicited tension: the same G# becomes accepted when the exercise asks for it.
    auto withTension = spec;
    withTension.solicitedTensions = { 8 };
    check (course::classifyNote (8, withTension) == course::NoteRole::tension,
           "G# is accepted when the exercise solicits the tension");

    // A play of all rest notes passes at 100%.
    const auto note = [] (int midi) { return course::NoteEvent { 0.0, midi, 0.0f }; };
    std::vector<course::NoteEvent> allRest { note (69), note (72), note (76), note (79) };  // A4 C5 E5 G5
    auto r = course::evaluateImprovisation (allRest, spec);
    checkClose (r.accuracy, 1.0, 1e-9, "all rest notes pass at 100%");
    check (r.passed, "an improvisation of rest notes passes the 90% gate");
    check (r.errors == 0, "rest notes produce no errors");

    // An unsolicited tension is an error and drags the accuracy below the gate.
    std::vector<course::NoteEvent> withBad { note (69), note (72), note (80) };  // A4 C5 G#5
    auto bad = course::evaluateImprovisation (withBad, spec);
    check (bad.errors == 1, "the unsolicited G# counts as one error");
    check (! bad.passed, "a phrase with an unsolicited tension fails the 90% gate");

    // Chromatic passing tone: F# (6) resolves up to G (7), both accepted? F# is
    // outside the context, but it is a semitone below G (a scale tone) and moves
    // into it — so it is accepted as a passing tone.
    std::vector<course::NoteEvent> passing { note (66), note (67) };  // F#4 -> G4
    auto pass = course::evaluateImprovisation (passing, spec);
    check (pass.passing == 1, "the chromatic approach F# is accepted as a passing tone");
    check (pass.errors == 0, "a resolving chromatic approach is not an error");
    check (pass.passed, "a phrase that resolves its chromatic note passes");

    // The same chromatic note, but not resolving, stays an error.
    std::vector<course::NoteEvent> unresolved { note (67), note (66) };  // G4 -> F#4
    auto un = course::evaluateImprovisation (unresolved, spec);
    check (un.errors == 1, "a chromatic note that does not resolve is an error");
}

// Module 2 — Etapa 2. It must follow the same shape as module 1: explanation
// (>=5 pages per topic) with images, audio and scores, 3..5 exercises per topic,
// and part of the exercises played on the instrument and verified by the app.
void testModule2()
{
    std::cout << "Module2\n";
    using namespace cursomusica;

    const auto* m2 = ModuleCatalog::findModule (2);
    check (m2 != nullptr, "module 2 exists");
    if (m2 == nullptr)
        return;

    check (m2->implemented, "module 2 is implemented");
    check (m2->number == 2, "module 2 has number 2");
    check (m2->usesTempo, "module 2 uses a BPM target");
    check (m2->targetBpm == 64, "module 2 target BPM is 64 (MUSIC.md)");
    check (m2->lessons.size() == 8, "module 2 has eight topics (A..H)");
    check (m2->exercises.size() >= 30, "module 2 lists a full exercise set");

    // Every topic A..H has 3..5 exercises (client: "de 3 a 5 exercícios por tópico").
    for (const auto& topic : m2->lessons)
    {
        int count = 0;
        for (const auto& e : m2->exercises)
            if (e.lessonId == topic.id)
                ++count;
        check (count >= 3, juce::String ("topic ") + topic.id + " has at least three exercises");
        check (count <= 5, juce::String ("topic ") + topic.id + " has at most five exercises");
    }

    // Every exercise is tied to a topic and its id follows EX-2.<topico>.<n>.
    for (const auto& e : m2->exercises)
    {
        check (e.lessonId.isNotEmpty(), "exercise " + e.id + " is tied to a topic");
        if (! e.isGate)
            check (e.id.startsWith ("EX-2."), "exercise " + e.id + " follows EX-2.<topico>.<n>");
    }

    // Part of the exercises is played on the instrument and verified by the
    // detector: at least one interval exercise per topic (client request).
    juce::StringArray intervalTopics;
    for (const auto& e : m2->exercises)
        if (e.interval.semitones > 0 && e.lessonId.isNotEmpty())
            intervalTopics.addIfNotAlreadyThere (e.lessonId);
    for (const auto& topic : { "A", "B", "C", "D", "E", "G", "H" })
        check (intervalTopics.contains (topic),
               juce::String ("topic ") + topic + " has a playable interval exercise");

    // An interval exercise must not gate on the grid, and the app must be able
    // to verify it (playable = quiz or a spec the evaluator understands).
    for (const auto& e : m2->exercises)
        if (e.interval.semitones > 0)
        {
            check (! e.usesGrid, "interval exercise " + e.id + " is not grid-gated");
            check (e.interval.repeats >= 1, "interval exercise " + e.id + " asks for at least one repeat");
            check (e.interval.semitones >= 1 && e.interval.semitones <= 12,
                   "interval exercise " + e.id + " has a valid semitone distance");
        }

    // Explanation: >=5 pages per topic, at least one table and one image, and
    // the media the client asked for (images, audio, scores with audio).
    auto detailChars = [] (const LessonBlock& topic)
    {
        int total = 0;
        for (const auto& item : topic.detail)
        {
            total += item.text.length();
            for (const auto& cell : item.columns)
                total += cell.length();
            for (const auto& row : item.rows)
                for (const auto& cell : row)
                    total += cell.length();
        }
        return total;
    };

    bool anyAudio = false;
    bool anyScore = false;
    for (const auto& topic : m2->lessons)
    {
        const int chars = detailChars (topic);
        check (chars >= content::minTopicChars,
               juce::String ("topic ") + topic.id + " has at least "
                   + juce::String (content::minPages) + " pages (" + juce::String (chars) + " chars)");

        int images = 0, tables = 0, audios = 0, scores = 0;
        for (const auto& item : topic.detail)
        {
            if (item.kind == ContentKind::image) ++images;
            else if (item.kind == ContentKind::table) ++tables;
            else if (item.kind == ContentKind::audio) ++audios;
            else if (item.kind == ContentKind::score) ++scores;
        }
        check (images >= 1, juce::String ("topic ") + topic.id + " has at least one image");
        check (tables >= 1, juce::String ("topic ") + topic.id + " has at least one table");
        anyAudio = anyAudio || audios > 0;
        anyScore = anyScore || scores > 0;
    }
    check (anyAudio, "module 2 demonstrates intervals with audio (REQ-004)");
    check (anyScore, "module 2 has scores with their audio (REQ-004)");

    // Every diagram and score named by the content is embedded in the binary,
    // and every audio/score item actually carries notes to play.
    for (const auto& topic : m2->lessons)
        for (const auto& item : topic.detail)
        {
            if (item.kind == ContentKind::image || item.kind == ContentKind::score)
                check (content::diagramExists (item.imageName),
                       juce::String ("topic ") + topic.id + " references the image '"
                           + item.imageName + "'");
            if (item.kind == ContentKind::audio || item.kind == ContentKind::score)
            {
                check (! item.notes.empty(),
                       juce::String ("topic ") + topic.id + " has a playable example");
                for (const int midi : item.notes)
                    check (midi >= 0 && midi <= 127,
                           juce::String ("topic ") + topic.id + " example uses a valid MIDI note");
            }
        }

    // The module cites >=1 pattern and >=1 guitarist (REQ-007, REQ-010).
    check (m2->practice.patternId.isNotEmpty(), "module 2 cites a pattern");
    check (! m2->practice.guitarists.isEmpty(), "module 2 cites at least one guitarist");

    // The gate closes the module as a I–IV–V–I vamp on the grid (REQ-009).
    bool hasGate = false;
    for (const auto& e : m2->exercises)
        if (e.isGate)
        {
            hasGate = true;
            check (e.chordProgression.size() == 4, "module 2 gate has four chords");
            check (e.chordProgression.front() == std::vector<int> ({ 0, 4, 7 }),
                   "module 2 gate opens on C major");
        }
    check (hasGate, "module 2 has a gate exercise");

    // The catalog shape is asserted generically by checkModuleCatalogShape(),
    // called from testModuleCatalog(), so this test does not pin which later
    // modules exist (AGENTS.md §4.1).
    checkModuleCatalogShape (ModuleCatalog::getModules());
}

// Module 3 — Etapa 3: ritmo, leitura e levadas. It must follow the same shape as
// module 2: explanation (>=5 pages per topic) with images, audio and scores,
// 3..5 exercises per topic, and part of the exercises played on the instrument.
// This is the most rhythmic module of the level, so the playable exercises are
// graded on the metronome grid (usesGrid = true, REQ-015).
void testModule3()
{
    std::cout << "Module3\n";
    using namespace cursomusica;

    const auto* m3 = ModuleCatalog::findModule (3);
    check (m3 != nullptr, "module 3 exists");
    if (m3 == nullptr)
        return;

    check (m3->implemented, "module 3 is implemented");
    check (m3->number == 3, "module 3 has number 3");
    check (m3->usesTempo, "module 3 uses a BPM target");
    check (m3->targetBpm == 68, "module 3 target BPM is 68 (MUSIC.md)");
    checkClose (m3->onGridTarget, 0.77, 0.001, "module 3 on-grid target is 0.77 (MUSIC.md)");
    check (m3->level == 2, "module 3 is level 2 (vamps de 2 acordes, MUSIC.md)");
    check (m3->lessons.size() == 8, "module 3 has eight topics (A..H)");
    check (m3->exercises.size() >= 24, "module 3 lists a full exercise set");

    // Every topic A..H has 3..5 exercises (client: "de 3 a 5 exercícios por tópico").
    for (const auto& topic : m3->lessons)
    {
        int count = 0;
        for (const auto& e : m3->exercises)
            if (e.lessonId == topic.id)
                ++count;
        check (count >= 3, juce::String ("topic ") + topic.id + " has at least three exercises");
        check (count <= 5, juce::String ("topic ") + topic.id + " has at most five exercises");
    }

    // Every exercise is tied to a topic and its id follows EX-3.<topico>.<n>.
    for (const auto& e : m3->exercises)
    {
        check (e.lessonId.isNotEmpty(), "exercise " + e.id + " is tied to a topic");
        if (! e.isGate)
            check (e.id.startsWith ("EX-3."), "exercise " + e.id + " follows EX-3.<topico>.<n>");
    }

    // Part of the exercises is played on the instrument and verified by the
    // detector (client request): every topic needs at least one exercise that is
    // really played — a quiz alone does not satisfy this. A separate check below
    // covers the broader "has a playable exercise" notion.
    juce::StringArray playedTopics;
    juce::StringArray playableTopics;
    for (const auto& e : m3->exercises)
    {
        if (e.lessonId.isEmpty())
            continue;

        const bool played = ! e.targets.empty() || ! e.chordPitchClasses.empty()
                                || ! e.chordProgression.empty();
        if (played && ! playedTopics.contains (e.lessonId))
            playedTopics.add (e.lessonId);

        const bool playable = played || e.isQuiz();
        if (playable && ! playableTopics.contains (e.lessonId))
            playableTopics.add (e.lessonId);
    }
    for (const auto& topic : { "A", "B", "C", "D", "E", "F", "G", "H" })
    {
        check (playedTopics.contains (topic),
               juce::String ("topic ") + topic + " has an exercise played on the instrument");
        check (playableTopics.contains (topic),
               juce::String ("topic ") + topic + " has a playable exercise");
    }

    // The rhythmic module grades its playable exercises on the grid (REQ-015):
    // every playable non-quiz exercise keeps usesGrid = true, and carries a spec
    // the evaluator understands (targets, a chord or a chord progression).
    int gridExercises = 0;
    for (const auto& e : m3->exercises)
    {
        if (e.isQuiz() || e.isGate)
            continue;

        const bool playable = ! e.targets.empty() || ! e.chordPitchClasses.empty()
                                || ! e.chordProgression.empty();
        if (! playable)
            continue;

        check (e.usesGrid, "playable exercise " + e.id + " is graded on the grid");
        ++gridExercises;
    }
    check (gridExercises >= 8, "module 3 has several grid-graded playable exercises");

    // Every quiz question has a valid answer key.
    for (const auto& e : m3->exercises)
        for (const auto& q : e.quiz)
            check (q.correctIndex >= 0 && q.correctIndex < q.options.size(),
                   "quiz question of " + e.id + " has a valid answer key");

    // Explanation: >=5 pages per topic, at least one table and one image, and
    // the media the client asked for (images, audio, scores with audio).
    auto detailChars = [] (const LessonBlock& topic)
    {
        int total = 0;
        for (const auto& item : topic.detail)
        {
            total += item.text.length();
            for (const auto& cell : item.columns)
                total += cell.length();
            for (const auto& row : item.rows)
                for (const auto& cell : row)
                    total += cell.length();
        }
        return total;
    };

    bool anyAudio = false;
    bool anyScore = false;
    for (const auto& topic : m3->lessons)
    {
        const int chars = detailChars (topic);
        check (chars >= content::minTopicChars,
               juce::String ("topic ") + topic.id + " has at least "
                   + juce::String (content::minPages) + " pages (" + juce::String (chars) + " chars)");

        int images = 0, tables = 0, audios = 0, scores = 0;
        for (const auto& item : topic.detail)
        {
            if (item.kind == ContentKind::image) ++images;
            else if (item.kind == ContentKind::table) ++tables;
            else if (item.kind == ContentKind::audio) ++audios;
            else if (item.kind == ContentKind::score) ++scores;
        }
        check (images >= 1, juce::String ("topic ") + topic.id + " has at least one image");
        check (tables >= 1, juce::String ("topic ") + topic.id + " has at least one table");
        anyAudio = anyAudio || audios > 0;
        anyScore = anyScore || scores > 0;
    }
    check (anyAudio, "module 3 demonstrates the rhythm with audio (REQ-004)");
    check (anyScore, "module 3 has scores with their audio (REQ-004)");

    // Every diagram and score named by the content is embedded in the binary,
    // and every audio/score item actually carries notes to play.
    for (const auto& topic : m3->lessons)
        for (const auto& item : topic.detail)
        {
            if (item.kind == ContentKind::image || item.kind == ContentKind::score)
                check (content::diagramExists (item.imageName),
                       juce::String ("topic ") + topic.id + " references the image '"
                           + item.imageName + "'");
            if (item.kind == ContentKind::audio || item.kind == ContentKind::score)
            {
                check (! item.notes.empty(),
                       juce::String ("topic ") + topic.id + " has a playable example");
                for (const int midi : item.notes)
                    check (midi >= 0 && midi <= 127,
                           juce::String ("topic ") + topic.id + " example uses a valid MIDI note");
            }
        }

    // The rhythmic cells the metronome shows (REQ-015): the counting syllables.
    check (m3->rhythm.size() >= 3, "module 3 teaches the counting cells (REQ-015)");
    check (m3->rhythm.front().syllable == juce::String::fromUTF8 ("TÁ"),
           "module 3 quarter-note cell is counted TÁ");

    // The module cites >=1 pattern and >=1 guitarist (REQ-007, REQ-010).
    check (m3->practice.patternId.isNotEmpty(), "module 3 cites a pattern");
    check (! m3->practice.guitarists.isEmpty(), "module 3 cites at least one guitarist");
    check (m3->sources.size() >= 1, "module 3 cites its curated apostilas (REQ-006)");

    // The gate closes the module as a two-chord vamp on the grid (REQ-009).
    bool hasGate = false;
    for (const auto& e : m3->exercises)
        if (e.isGate)
        {
            hasGate = true;
            check (e.chordProgression.size() == 4, "module 3 gate has four chords");
            check (e.chordProgression.front() == std::vector<int> ({ 0, 4, 7 }),
                   "module 3 gate opens on C major");
        }
    check (hasGate, "module 3 has a gate exercise");
}

void testModule4()
{
    std::cout << "Module4\n";
    using namespace cursomusica;

    const auto* m4 = ModuleCatalog::findModule (4);
    check (m4 != nullptr, "module 4 exists");
    if (m4 == nullptr)
        return;

    check (m4->implemented, "module 4 is implemented");
    check (m4->number == 4, "module 4 has number 4");
    check (m4->usesTempo, "module 4 uses a BPM target");
    check (m4->targetBpm == 72, "module 4 target BPM is 72 (MUSIC.md)");
    check (m4->level == 2, "module 4 is level 2 (MUSIC.md)");
    check (m4->title == juce::String::fromUTF8 ("Construção de acordes: tríades e tétrades"),
           "module 4 carries the Etapa 4 title");
    check (m4->lessons.size() == 9, "module 4 has nine topics (A..I)");
    check (m4->lessons.front().id == "A" && m4->lessons.back().id == "I",
           "module 4 blocks run A..I in order");

    // Every topic A..I has 3..5 exercises (client: "de 3 a 5 exercícios por tópico").
    for (const auto& topic : m4->lessons)
    {
        int count = 0;
        for (const auto& e : m4->exercises)
            if (e.lessonId == topic.id)
                ++count;
        check (count >= 3, juce::String ("topic ") + topic.id + " has at least three exercises");
        check (count <= 5, juce::String ("topic ") + topic.id + " has at most five exercises");
    }

    // Every exercise is tied to a topic and its id follows EX-4.<topico>.<n>,
    // numbered in order per topic.
    for (const auto& e : m4->exercises)
    {
        check (e.lessonId.isNotEmpty(), "exercise " + e.id + " is tied to a topic");
        if (! e.isGate)
            check (e.id.startsWith ("EX-4."), "exercise " + e.id + " follows EX-4.<topico>.<n>");
    }
    for (const auto& topic : m4->lessons)
    {
        const auto prefix = juce::String ("EX-4.") + topic.id + ".";
        int expected = 0;
        for (const auto& e : m4->exercises)
            if (e.lessonId == topic.id && ! e.isGate)
            {
                ++expected;
                check (e.id == prefix + juce::String (expected),
                       juce::String ("exercise ids of topic ") + topic.id
                           + " are numbered in order (" + e.id + ")");
            }
    }

    // Part of the exercises is played on the instrument and verified by the
    // detector: every topic owns at least one playable exercise (a chord the app
    // recognises by pitch classes, an interval it measures, or a quiz).
    for (const auto& topic : m4->lessons)
    {
        bool playable = false;
        for (const auto& e : m4->exercises)
            if (e.lessonId == topic.id)
                playable = playable || e.isQuiz() || ! e.chordPitchClasses.empty()
                            || e.interval.semitones > 0 || ! e.targets.empty()
                            || ! e.chordProgression.empty();
        check (playable, juce::String ("topic ") + topic.id + " has at least one executable exercise");
    }

    // At least one chord exercise per topic is verified by the detector (the app
    // recognises the notes of the chord, accepting any position on the neck).
    juce::StringArray chordTopics;
    for (const auto& e : m4->exercises)
        if (! e.chordPitchClasses.empty() && e.lessonId.isNotEmpty())
            chordTopics.addIfNotAlreadyThere (e.lessonId);
    for (const auto& topic : { "A", "B", "C", "D", "E", "F", "G", "H", "I" })
        check (chordTopics.contains (topic),
               juce::String ("topic ") + topic + " has a chord exercise recognised by the app");

    // A chord exercise must not gate on the grid, and its pitch classes are valid.
    for (const auto& e : m4->exercises)
        if (! e.chordPitchClasses.empty())
        {
            check (! e.usesGrid, "chord exercise " + e.id + " is not grid-gated");
            check (e.chordPitchClasses.size() >= 3,
                   "chord exercise " + e.id + " asks for at least three notes");
            for (const int pc : e.chordPitchClasses)
                check (pc >= 0 && pc <= 11,
                       "chord exercise " + e.id + " uses a valid pitch class");
        }

    // An interval exercise must not gate on the grid and must be valid.
    for (const auto& e : m4->exercises)
        if (e.interval.semitones > 0)
        {
            check (! e.usesGrid, "interval exercise " + e.id + " is not grid-gated");
            check (e.interval.repeats >= 1, "interval exercise " + e.id + " asks for at least one repeat");
            check (e.interval.semitones >= 1 && e.interval.semitones <= 12,
                   "interval exercise " + e.id + " has a valid semitone distance");
        }

    // Explanation: >=5 pages per topic, at least one table and one image, and the
    // media the client asked for (images, audio, scores with audio).
    auto detailChars = [] (const LessonBlock& topic)
    {
        int total = 0;
        for (const auto& item : topic.detail)
        {
            total += item.text.length();
            for (const auto& cell : item.columns)
                total += cell.length();
            for (const auto& row : item.rows)
                for (const auto& cell : row)
                    total += cell.length();
        }
        return total;
    };

    bool anyAudio = false;
    bool anyScore = false;
    for (const auto& topic : m4->lessons)
    {
        const int chars = detailChars (topic);
        check (chars >= content::minTopicChars,
               juce::String ("topic ") + topic.id + " has at least "
                   + juce::String (content::minPages) + " pages (" + juce::String (chars) + " chars)");

        int images = 0, tables = 0, audios = 0, scores = 0;
        for (const auto& item : topic.detail)
        {
            if (item.kind == ContentKind::image) ++images;
            else if (item.kind == ContentKind::table) ++tables;
            else if (item.kind == ContentKind::audio) ++audios;
            else if (item.kind == ContentKind::score) ++scores;
        }
        check (images >= 1, juce::String ("topic ") + topic.id + " has at least one image");
        check (tables >= 1, juce::String ("topic ") + topic.id + " has at least one table");
        anyAudio = anyAudio || audios > 0;
        anyScore = anyScore || scores > 0;
    }
    check (anyAudio, "module 4 demonstrates chords with audio (REQ-004)");
    check (anyScore, "module 4 has scores with their audio (REQ-004)");

    // Every diagram and score named by the content is embedded in the binary,
    // and every audio/score item actually carries notes to play (a score without
    // its audio is a defect).
    for (const auto& topic : m4->lessons)
        for (const auto& item : topic.detail)
        {
            if (item.kind == ContentKind::image || item.kind == ContentKind::score)
                check (content::diagramExists (item.imageName),
                       juce::String ("topic ") + topic.id + " references the image '"
                           + item.imageName + "'");
            if (item.kind == ContentKind::audio || item.kind == ContentKind::score)
            {
                check (! item.notes.empty(),
                       juce::String ("topic ") + topic.id + " has a playable example");
                for (const int midi : item.notes)
                    check (midi >= 0 && midi <= 127,
                           juce::String ("topic ") + topic.id + " example uses a valid MIDI note");
            }
        }

    // The module cites >=1 pattern and >=1 guitarist (REQ-007, REQ-010) and the
    // curated apostilas (REQ-006).
    check (m4->practice.patternId.isNotEmpty(), "module 4 cites a pattern");
    check (! m4->practice.guitarists.isEmpty(), "module 4 cites at least one guitarist");
    check (m4->sources.size() >= 3, "module 4 cites its curated apostilas");

    // The gate closes the module as a I–vi–IV–V vamp on the grid (REQ-009).
    bool hasGate = false;
    for (const auto& e : m4->exercises)
        if (e.isGate)
        {
            hasGate = true;
            check (e.chordProgression.size() == 4, "module 4 gate has four chords");
            check (e.chordProgression.front() == std::vector<int> ({ 0, 4, 7 }),
                   "module 4 gate opens on C major");
            check (e.chordProgression[1] == std::vector<int> ({ 9, 0, 4 }),
                   "module 4 gate moves to A minor");
        }
    check (hasGate, "module 4 has a gate exercise");

    // The score `m4_partitura_familia` shows the major triad and then the two
    // notes that move down to turn it into the diminished triad (Dó–Mi–Sol →
    // Dó–Mi♭–Sol♭). Its audio must match the image note for note: pitch classes
    // 0, 4, 7 (major) then 3, 6 (the diminished third and fifth). The visual
    // side is guaranteed by the single definition of the score in
    // tools/make_diagrams.py, which draws exactly these notes; this check
    // guards the audio that the app actually plays against that definition.
    for (const auto& topic : m4->lessons)
        for (const auto& item : topic.detail)
            if (item.kind == ContentKind::score && item.imageName == "m4_partitura_familia")
            {
                std::vector<int> pcs;
                for (const int m : item.notes)
                    pcs.push_back (m % 12);
                check (pcs == std::vector<int> ({ 0, 4, 7, 3, 6 }),
                       "family score audio matches the image (Dó–Mi–Sol → Mi♭–Sol♭)");
            }
}

// Module 5 — Etapa 5: campo harmônico maior e funções harmônicas. It must follow
// the same shape as module 2: explanation (>=5 pages per topic) with images,
// audio and scores, 3..5 exercises per topic, and part of the exercises played
// on the instrument and verified by the app (chords, scale notes or a
// progression).
void testModule5()
{
    std::cout << "Module5\n";
    using namespace cursomusica;

    const auto* m5 = ModuleCatalog::findModule (5);
    check (m5 != nullptr, "module 5 exists");
    if (m5 == nullptr)
        return;

    check (m5->implemented, "module 5 is implemented");
    check (m5->number == 5, "module 5 has number 5");
    check (m5->usesTempo, "module 5 uses a BPM target");
    check (m5->level == 3, "module 5 is level 3 (MUSIC.md)");
    check (m5->targetBpm == 76, "module 5 target BPM is 76 (MUSIC.md)");
    checkClose (m5->onGridTarget, 0.79, 1e-6, "module 5 on-grid target is 0.79 (MUSIC.md)");
    check (m5->lessons.size() == 10, "module 5 has ten topics (A..J)");
    check (m5->lessons.front().id == "A" && m5->lessons.back().id == "J",
           "module 5 topics run A..J in order");
    check (m5->exercises.size() >= 30, "module 5 lists a full exercise set");

    // Every topic A..J has 3..5 exercises (client: "de 3 a 5 exercícios por tópico").
    for (const auto& topic : m5->lessons)
    {
        int count = 0;
        for (const auto& e : m5->exercises)
            if (e.lessonId == topic.id)
                ++count;
        check (count >= 3, juce::String ("topic ") + topic.id + " has at least three exercises");
        check (count <= 5, juce::String ("topic ") + topic.id + " has at most five exercises");
    }

    // Every exercise is tied to a topic and its id follows EX-5.<topico>.<n>.
    for (const auto& e : m5->exercises)
    {
        check (e.lessonId.isNotEmpty(), "exercise " + e.id + " is tied to a topic");
        if (! e.isGate)
            check (e.id.startsWith ("EX-5."), "exercise " + e.id + " follows EX-5.<topico>.<n>");
    }

    // Part of the exercises is played on the instrument and verified by the
    // detector: at least one playable exercise per topic (client request).
    juce::StringArray playableTopics;
    for (const auto& e : m5->exercises)
    {
        const bool playable = e.isQuiz() || ! e.targets.empty() || ! e.chordPitchClasses.empty()
                                || ! e.chordProgression.empty();
        if (playable && e.lessonId.isNotEmpty() && ! playableTopics.contains (e.lessonId))
            playableTopics.add (e.lessonId);
    }
    for (const auto& topic : m5->lessons)
        check (playableTopics.contains (topic.id),
               juce::String ("topic ") + topic.id + " has a playable exercise");

    // At least one exercise per topic is played on the instrument (chords, notes
    // or a progression the app recognises) — not only a quiz.
    juce::StringArray instrumentTopics;
    for (const auto& e : m5->exercises)
        if (! e.targets.empty() || ! e.chordPitchClasses.empty() || ! e.chordProgression.empty())
            instrumentTopics.addIfNotAlreadyThere (e.lessonId);
    for (const auto& topic : { "A", "B", "C", "D", "E", "F", "G", "H", "I", "J" })
        check (instrumentTopics.contains (topic),
               juce::String ("topic ") + topic + " has an instrument-played exercise");

    // The playable identification exercises must not gate on the grid, and the
    // app must be able to verify them (chord/notes in a valid MIDI range).
    for (const auto& e : m5->exercises)
    {
        if (! e.targets.empty() || ! e.chordPitchClasses.empty())
        {
            check (! e.usesGrid, "identification exercise " + e.id + " is not grid-gated");
            for (const auto& t : e.targets)
                check (t.midi >= 0 && t.midi <= 127,
                       "exercise " + e.id + " uses a valid MIDI note");
            for (const int pc : e.chordPitchClasses)
                check (pc >= 0 && pc <= 11,
                       "exercise " + e.id + " uses a valid pitch class");
        }
        if (! e.chordProgression.empty())
        {
            // The gate is played on the metronome grid; the identification
            // progression exercises (EX-5.H.2/EX-5.J.2) are not.
            check (e.usesGrid == e.isGate,
                   "progression exercise " + e.id + " grid flag matches its gate role");
            for (const auto& chord : e.chordProgression)
                check (chord.size() >= 3, "exercise " + e.id + " chords have at least three notes");
        }
    }

    // Explanation: >=5 pages per topic, at least one table and one image, and
    // the media the client asked for (images, audio, scores with audio).
    auto detailChars = [] (const LessonBlock& topic)
    {
        int total = 0;
        for (const auto& item : topic.detail)
        {
            total += item.text.length();
            for (const auto& cell : item.columns)
                total += cell.length();
            for (const auto& row : item.rows)
                for (const auto& cell : row)
                    total += cell.length();
        }
        return total;
    };

    bool anyAudio = false;
    bool anyScore = false;
    for (const auto& topic : m5->lessons)
    {
        const int chars = detailChars (topic);
        check (chars >= content::minTopicChars,
               juce::String ("topic ") + topic.id + " has at least "
                   + juce::String (content::minPages) + " pages (" + juce::String (chars) + " chars)");

        int images = 0, tables = 0, audios = 0, scores = 0;
        for (const auto& item : topic.detail)
        {
            if (item.kind == ContentKind::image) ++images;
            else if (item.kind == ContentKind::table) ++tables;
            else if (item.kind == ContentKind::audio) ++audios;
            else if (item.kind == ContentKind::score) ++scores;
        }
        check (images >= 1, juce::String ("topic ") + topic.id + " has at least one image");
        check (tables >= 1, juce::String ("topic ") + topic.id + " has at least one table");
        anyAudio = anyAudio || audios > 0;
        anyScore = anyScore || scores > 0;
    }
    check (anyAudio, "module 5 demonstrates the field with audio (REQ-004)");
    check (anyScore, "module 5 has scores with their audio (REQ-004)");

    // Every diagram and score named by the content is embedded in the binary,
    // and every audio/score item actually carries notes to play.
    for (const auto& topic : m5->lessons)
        for (const auto& item : topic.detail)
        {
            if (item.kind == ContentKind::image || item.kind == ContentKind::score)
                check (content::diagramExists (item.imageName),
                       juce::String ("topic ") + topic.id + " references the image '"
                           + item.imageName + "'");
            if (item.kind == ContentKind::audio || item.kind == ContentKind::score)
            {
                check (! item.notes.empty(),
                       juce::String ("topic ") + topic.id + " has a playable example");
                for (const int midi : item.notes)
                    check (midi >= 0 && midi <= 127,
                           juce::String ("topic ") + topic.id + " example uses a valid MIDI note");
            }
        }

    // The module cites >=1 pattern and >=1 guitarist (REQ-007, REQ-010).
    check (m5->practice.patternId.isNotEmpty(), "module 5 cites a pattern");
    check (! m5->practice.guitarists.isEmpty(), "module 5 cites at least one guitarist");
    check (! m5->sources.isEmpty(), "module 5 cites its curated apostilas");

    // The quiz answers must not all sit on the same option, otherwise the
    // exercise could be passed by always ticking the first alternative and the
    // 90% gate would not measure learning (client request). Every answer index
    // used by any question must appear, and none may dominate the set.
    {
        std::map<int, int> answerCounts;
        int totalQuestions = 0;
        for (const auto& e : m5->exercises)
            for (const auto& q : e.quiz)
            {
                check (q.correctIndex >= 0 && q.correctIndex < q.options.size(),
                       "question '" + q.prompt.substring (0, 32) + "…' has a valid correct index");
                ++answerCounts[q.correctIndex];
                ++totalQuestions;
            }

        check (totalQuestions >= 50, "module 5 has a substantial question set");
        check (answerCounts.size() >= 3,
               "module 5 quiz answers are spread over at least three options");
        for (const auto& entry : answerCounts)
            check (entry.second < totalQuestions,
                   "no single option holds every answer of module 5");
        // The correct option must not always be the first one.
        const int firstOptionAnswers = answerCounts.count (0) > 0 ? answerCounts.at (0) : 0;
        check (firstOptionAnswers < totalQuestions,
               "module 5 does not put every answer on the first option");
    }

    // The gate closes the module as a I–IV–V–I progression of the harmonic field
    // on the grid (REQ-009).
    bool hasGate = false;
    for (const auto& e : m5->exercises)
        if (e.isGate)
        {
            hasGate = true;
            check (e.usesGrid, "module 5 gate is played on the metronome grid");
            check (e.chordProgression.size() == 4, "module 5 gate has four chords");
            check (e.chordProgression.front() == std::vector<int> ({ 0, 4, 7 }),
                   "module 5 gate opens on the tonic (C major)");
            check (e.chordProgression.back() == std::vector<int> ({ 0, 4, 7 }),
                   "module 5 gate closes on the tonic (C major)");
        }
    check (hasGate, "module 5 has a gate exercise");

    // The catalog shape (unique numbers, contiguous implementations, content in
    // every implemented module) is asserted generically by
    // checkModuleCatalogShape(), called from testModuleCatalog().
}

// A playable example is coherent when its notes really are what its caption
// declares: every chord named in the caption is a subset of the notes played,
// and every note belongs to the scale named in the caption. This catches the
// class of defect the review panel found (a score whose audio played F7 while
// the caption said Fm7, a mode whose audio had the wrong seventh).
namespace
{
    struct NamedChord { juce::String symbol; int root; std::vector<int> pitchClasses; };

    int pitchClassOfLetter (juce::juce_wchar c)
    {
        switch (c)
        {
            case 'C': return 0;  case 'D': return 2;  case 'E': return 4;
            case 'F': return 5;  case 'G': return 7;  case 'A': return 9;
            case 'B': return 11; default: return -1;
        }
    }

    bool isAsciiLetter (juce::juce_wchar c)
    {
        return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
    }

    // Chord qualities used across the course, longest symbol first so that
    // "m7(b5)" is matched before "m7" and "maj7" before "m".
    const std::vector<std::pair<juce::String, std::vector<int>>>& chordQualities()
    {
        static const std::vector<std::pair<juce::String, std::vector<int>>> qualities = {
            { "m7(b5)", { 0, 3, 6, 10 } }, { "maj7", { 0, 4, 7, 11 } },
            { "m7M",   { 0, 3, 7, 11 } },  { "dim7", { 0, 3, 6, 9 } },
            { "sus4",  { 0, 5, 7 } },      { "sus2", { 0, 2, 7 } },
            { "add9",  { 0, 2, 4, 7 } },   { "aug",  { 0, 4, 8 } },
            { "7M",    { 0, 4, 7, 11 } },  { "dim",  { 0, 3, 6 } },
            { "m7",    { 0, 3, 7, 10 } },  { "m",    { 0, 3, 7 } },
            { "7",     { 0, 4, 7, 10 } },  { "6",    { 0, 4, 7, 9 } },
        };
        return qualities;
    }

    std::vector<NamedChord> declaredChords (const juce::String& caption)
    {
        std::vector<NamedChord> out;
        for (int i = 0; i < caption.length(); ++i)
        {
            const auto c = caption[i];
            const int rootPc = pitchClassOfLetter (c);
            if (rootPc < 0)
                continue;
            if (i > 0 && isAsciiLetter (caption[i - 1]))
                continue;

            int j = i + 1;
            int root = rootPc;
            if (j < caption.length() && (caption[j] == '#' || caption[j] == 'b'))
            {
                root += (caption[j] == '#') ? 1 : -1;
                ++j;
            }

            for (const auto& q : chordQualities())
            {
                const auto& suffix = q.first;
                if (caption.substring (j, j + suffix.length()) != suffix)
                    continue;
                const int end = j + suffix.length();
                if (end < caption.length() && isAsciiLetter (caption[end]))
                    break;

                NamedChord chord;
                chord.symbol = caption.substring (i, end);
                chord.root = ((root % 12) + 12) % 12;
                for (const int interval : q.second)
                    chord.pitchClasses.push_back ((chord.root + interval) % 12);
                out.push_back (std::move (chord));
                i = end - 1;
                break;
            }
        }
        return out;
    }

    // Scales/modes named in captions, as pitch-class sets from the tonic. Longest
    // name first ("lidio aumentado" before "lidio").
    const std::vector<std::pair<juce::String, std::vector<int>>>& namedScales()
    {
        static const std::vector<std::pair<juce::String, std::vector<int>>> scales = {
            { "lidio aumentado",           { 0, 2, 4, 6, 8, 9, 11 } },
            { "locrio com segunda natural",{ 0, 2, 3, 5, 6, 8, 10 } },
            { "menor natural",             { 0, 2, 3, 5, 7, 8, 10 } },
            { "menor harmonica",           { 0, 2, 3, 5, 7, 8, 11 } },
            { "menor melodica",            { 0, 2, 3, 5, 7, 9, 11 } },
            { "lidio dominante",           { 0, 2, 4, 6, 7, 9, 10 } },
            { "frigio dominante",          { 0, 1, 4, 5, 7, 8, 10 } },
            { "escala alterada",           { 0, 1, 3, 4, 6, 8, 10 } },
            { "pentatonica menor",         { 0, 3, 5, 7, 10 } },
            { "mixolidio",                 { 0, 2, 4, 5, 7, 9, 10 } },
            { "dorico",                    { 0, 2, 3, 5, 7, 9, 10 } },
            { "frigio",                    { 0, 1, 3, 5, 7, 8, 10 } },
            { "lidio",                     { 0, 2, 4, 6, 7, 9, 11 } },
            { "locrio",                    { 0, 1, 3, 5, 6, 8, 10 } },
            { "jonio",                     { 0, 2, 4, 5, 7, 9, 11 } },
            { "eolio",                     { 0, 2, 3, 5, 7, 8, 10 } },
            { "escala maior",              { 0, 2, 4, 5, 7, 9, 11 } },
        };
        return scales;
    }

    juce::String foldAccents (juce::String s)
    {
        s = s.toLowerCase();
        const std::pair<const char*, const char*> replacements[] = {
            { "\xc3\xad", "i" }, { "\xc3\xb3", "o" }, { "\xc3\xb4", "o" },
            { "\xc3\xb5", "o" }, { "\xc3\xa1", "a" }, { "\xc3\xa2", "a" },
            { "\xc3\xa3", "a" }, { "\xc3\xa9", "e" }, { "\xc3\xaa", "e" },
            { "\xc3\xba", "u" }, { "\xc3\xa7", "c" },
        };
        for (const auto& r : replacements)
            s = s.replace (r.first, r.second);
        return s;
    }

    // Returns the pitch-class set of the scale named in the caption (rooted at
    // the caption's tonic implied by the first note), or empty if none is named.
    const std::pair<juce::String, std::vector<int>>* namedScale (const juce::String& caption)
    {
        const auto folded = foldAccents (caption);
        for (const auto& scale : namedScales())
            if (folded.contains (scale.first))
                return &scale;
        return nullptr;
    }
}

// Module 6 — Etapa 6: escalas menores e campos harmônicos. Same shape as module
// 2: >=5 pages per topic with images, tables, audio and scores, 3..5 exercises
// per topic, and part of the exercises played on the instrument and verified by
// the app.
void testModule6()
{
    std::cout << "Module6\n";
    using namespace cursomusica;

    const auto* m6 = ModuleCatalog::findModule (6);
    check (m6 != nullptr, "module 6 exists");
    if (m6 == nullptr)
        return;

    check (m6->implemented, "module 6 is implemented");
    check (m6->number == 6, "module 6 has number 6");
    check (m6->usesTempo, "module 6 uses a BPM target");
    check (m6->targetBpm == 80, "module 6 target BPM is 80 (MUSIC.md)");
    check (m6->level == 3, "module 6 is level 3 (MUSIC.md)");
    check (m6->lessons.size() == 9, "module 6 has nine topics (A..I)");
    check (m6->lessons.front().id == "A" && m6->lessons.back().id == "I",
           "module 6 topics run A..I in order");

    // Every topic A..I has 3..5 exercises (client: "de 3 a 5 exercícios por tópico").
    for (const auto& topic : m6->lessons)
    {
        int count = 0;
        for (const auto& e : m6->exercises)
            if (e.lessonId == topic.id)
                ++count;
        check (count >= 3, juce::String ("topic ") + topic.id + " has at least three exercises");
        check (count <= 5, juce::String ("topic ") + topic.id + " has at most five exercises");
    }

    // Every exercise is tied to a topic and its id follows EX-6.<topico>.<n>.
    for (const auto& e : m6->exercises)
    {
        check (e.lessonId.isNotEmpty(), "exercise " + e.id + " is tied to a topic");
        if (! e.isGate)
            check (e.id.startsWith ("EX-6."), "exercise " + e.id + " follows EX-6.<topico>.<n>");
    }

    // Ids are numbered in order per topic.
    for (const auto& topic : m6->lessons)
    {
        const auto prefix = juce::String ("EX-6.") + topic.id + ".";
        int expected = 0;
        for (const auto& e : m6->exercises)
            if (e.lessonId == topic.id && ! e.isGate)
            {
                ++expected;
                check (e.id == prefix + juce::String (expected),
                       juce::String ("exercise ids of topic ") + topic.id
                           + " are numbered in order (" + e.id + ")");
            }
    }

    // Part of the exercises is played on the instrument and verified by the
    // detector: at least one playable exercise per topic (quiz, interval or
    // chord), as module 1 and 2 require (client request).
    juce::StringArray playableTopics;
    for (const auto& e : m6->exercises)
    {
        const bool playable = e.isQuiz() || e.interval.semitones > 0
                                || ! e.targets.empty() || ! e.chordPitchClasses.empty()
                                || ! e.chordProgression.empty();
        if (playable && e.lessonId.isNotEmpty())
            playableTopics.addIfNotAlreadyThere (e.lessonId);
    }
    for (const auto& topic : { "A", "B", "C", "D", "E", "F", "G", "H", "I" })
        check (playableTopics.contains (topic),
               juce::String ("topic ") + topic + " has an executable exercise");

    // At least one interval exercise per topic (the app recognises the notes and
    // checks the distance, in any position of the neck).
    juce::StringArray intervalTopics;
    for (const auto& e : m6->exercises)
        if (e.interval.semitones > 0 && e.lessonId.isNotEmpty())
            intervalTopics.addIfNotAlreadyThere (e.lessonId);
    for (const auto& topic : { "A", "B", "C", "D", "E", "H", "I" })
        check (intervalTopics.contains (topic),
               juce::String ("topic ") + topic + " has a playable interval exercise");

    // An interval exercise must not gate on the grid, and the app must be able
    // to verify it.
    for (const auto& e : m6->exercises)
        if (e.interval.semitones > 0)
        {
            check (! e.usesGrid, "interval exercise " + e.id + " is not grid-gated");
            check (e.interval.repeats >= 1, "interval exercise " + e.id + " asks for at least one repeat");
            check (e.interval.semitones >= 1 && e.interval.semitones <= 12,
                   "interval exercise " + e.id + " has a valid semitone distance");
        }

    // Explanation: >=5 pages per topic, at least one table and one image, and
    // the media the client asked for (images, audio, scores with audio).
    auto detailChars = [] (const LessonBlock& topic)
    {
        int total = 0;
        for (const auto& item : topic.detail)
        {
            total += item.text.length();
            for (const auto& cell : item.columns)
                total += cell.length();
            for (const auto& row : item.rows)
                for (const auto& cell : row)
                    total += cell.length();
        }
        return total;
    };

    bool anyAudio = false;
    bool anyScore = false;
    for (const auto& topic : m6->lessons)
    {
        const int chars = detailChars (topic);
        check (chars >= content::minTopicChars,
               juce::String ("topic ") + topic.id + " has at least "
                   + juce::String (content::minPages) + " pages (" + juce::String (chars) + " chars)");

        int images = 0, tables = 0, audios = 0, scores = 0;
        for (const auto& item : topic.detail)
        {
            if (item.kind == ContentKind::image) ++images;
            else if (item.kind == ContentKind::table) ++tables;
            else if (item.kind == ContentKind::audio) ++audios;
            else if (item.kind == ContentKind::score) ++scores;
        }
        check (images >= 1, juce::String ("topic ") + topic.id + " has at least one image");
        check (tables >= 1, juce::String ("topic ") + topic.id + " has at least one table");
        anyAudio = anyAudio || audios > 0;
        anyScore = anyScore || scores > 0;
    }
    check (anyAudio, "module 6 demonstrates the minor scales with audio (REQ-004)");
    check (anyScore, "module 6 has scores with their audio (REQ-004)");

    // Every diagram and score named by the content is embedded in the binary,
    // and every audio/score item actually carries notes to play.
    for (const auto& topic : m6->lessons)
        for (const auto& item : topic.detail)
        {
            if (item.kind == ContentKind::image || item.kind == ContentKind::score)
                check (content::diagramExists (item.imageName),
                       juce::String ("topic ") + topic.id + " references the image '"
                           + item.imageName + "'");
            if (item.kind == ContentKind::audio || item.kind == ContentKind::score)
            {
                check (! item.notes.empty(),
                       juce::String ("topic ") + topic.id + " has a playable example");
                for (const int midi : item.notes)
                    check (midi >= 0 && midi <= 127,
                           juce::String ("topic ") + topic.id + " example uses a valid MIDI note");

                // Coherence (QA): the audio must really be what the caption says.
                // A score/audio whose caption names a chord or a scale has to
                // play those notes, so a musically wrong example fails the suite.
                std::set<int> played;
                for (const int midi : item.notes)
                    played.insert (((midi % 12) + 12) % 12);

                for (const auto& chord : declaredChords (item.text))
                {
                    if (played.count (chord.root) == 0)
                        continue; // the chord is only mentioned (e.g. a resolution target)
                    bool covered = true;
                    for (const int pc : chord.pitchClasses)
                        covered = covered && played.count (pc) > 0;
                    check (covered,
                           juce::String ("topic ") + topic.id + " plays " + chord.symbol
                               + " as its caption declares");
                }

                if (const auto* scale = namedScale (item.text))
                {
                    const int tonic = ((item.notes.front() % 12) + 12) % 12;
                    std::set<int> allowed;
                    for (const int interval : scale->second)
                        allowed.insert ((tonic + interval) % 12);
                    bool inScale = true;
                    for (const int pc : played)
                        inScale = inScale && allowed.count (pc) > 0;
                    check (inScale,
                           juce::String ("topic ") + topic.id + " plays the scale named in its caption ("
                               + scale->first + ")");

                    // Completeness (QA): the caption names the whole scale, so the
                    // example must sound every degree of it — an example that
                    // omits a degree (or, as a side effect, skips a step) is not
                    // the scale the caption declares.
                    bool complete = true;
                    for (const int pc : allowed)
                        complete = complete && played.count (pc) > 0;
                    check (complete,
                           juce::String ("topic ") + topic.id + " plays every degree of the scale named in its caption ("
                               + scale->first + ")");
                }
            }
        }

    // The module cites >=1 pattern and >=1 guitarist (REQ-007, REQ-010).
    check (m6->practice.patternId.isNotEmpty(), "module 6 cites a pattern");
    check (! m6->practice.guitarists.isEmpty(), "module 6 cites at least one guitarist");
    check (m6->sources.size() >= 1, "module 6 cites its curated apostilas");

    // The gate closes the module as a ii–V–i minor cadence on the grid (REQ-009).
    bool hasGate = false;
    for (const auto& e : m6->exercises)
        if (e.isGate)
        {
            hasGate = true;
            check (e.chordProgression.size() == 4, "module 6 gate has four chords");
            check (e.chordProgression.front() == std::vector<int> ({ 11, 2, 5, 9 }),
                   "module 6 gate opens on Bm7(b5) (ii of the minor field)");
            check (e.chordProgression.back() == std::vector<int> ({ 9, 0, 4, 7 }),
                   "module 6 gate closes on Am7 (i of the minor field)");
            check (e.usesGrid, "module 6 gate is grid-gated");
        }
    check (hasGate, "module 6 has a gate exercise");
}

// Module 7 — Etapa 7 (empilhamentos, estruturas modais e sonoridades). Same
// shape as module 2: >=5 pages per topic with images and tables, audio and
// scores with audio, 3..5 exercises per topic, part of them played on the
// instrument, and a gate on the grid.
void testModule7()
{
    std::cout << "Module7\n";
    using namespace cursomusica;

    const auto* m7 = ModuleCatalog::findModule (7);
    check (m7 != nullptr, "module 7 exists");
    if (m7 == nullptr)
        return;

    check (m7->implemented, "module 7 is implemented");
    check (m7->number == 7, "module 7 has number 7");
    check (m7->level == 3, "module 7 is level 3 (MUSIC.md)");
    check (m7->usesTempo, "module 7 uses a BPM target");
    check (m7->targetBpm == 84, "module 7 target BPM is 84 (MUSIC.md)");
    checkClose (m7->onGridTarget, 0.80, 1e-6, "module 7 on_grid target is 0.80");
    check (m7->lessons.size() == 10, "module 7 has ten topics (A..J)");
    check (m7->lessons.front().id == "A" && m7->lessons.back().id == "J",
           "module 7 topics run A..J in order");

    // Every topic A..J has 3..5 exercises (client: "de 3 a 5 exercícios por tópico").
    for (const auto& topic : m7->lessons)
    {
        int count = 0;
        for (const auto& e : m7->exercises)
            if (e.lessonId == topic.id)
                ++count;
        check (count >= 3, juce::String ("topic ") + topic.id + " has at least three exercises");
        check (count <= 5, juce::String ("topic ") + topic.id + " has at most five exercises");
    }

    // Every exercise is tied to a topic and its id follows EX-7.<topico>.<n>.
    for (const auto& e : m7->exercises)
    {
        check (e.lessonId.isNotEmpty(), "exercise " + e.id + " is tied to a topic");
        if (! e.isGate)
            check (e.id.startsWith ("EX-7."), "exercise " + e.id + " follows EX-7.<topico>.<n>");
    }

    // Part of the exercises is played on the instrument and verified by the
    // detector: at least one playable exercise per topic.
    for (const auto& topic : m7->lessons)
    {
        bool playable = false;
        for (const auto& e : m7->exercises)
            if (e.lessonId == topic.id
                && (! e.targets.empty() || ! e.chordPitchClasses.empty() || e.interval.semitones > 0))
                playable = true;
        check (playable, juce::String ("topic ") + topic.id + " has a playable exercise");
    }

    // Playable identification exercises must not gate on the grid, and the app
    // must be able to verify them.
    for (const auto& e : m7->exercises)
        if (e.interval.semitones > 0 || ! e.chordPitchClasses.empty() || ! e.targets.empty())
        {
            if (! e.isGate)
                check (! e.usesGrid, "playable exercise " + e.id + " is not grid-gated");
            check (e.interval.semitones >= 0 && e.interval.semitones <= 12,
                   "exercise " + e.id + " has a valid semitone distance");
        }

    // Explanation: >=5 pages per topic, at least one table and one image, and
    // the media the client asked for (images, audio, scores with audio).
    auto detailChars = [] (const LessonBlock& topic)
    {
        int total = 0;
        for (const auto& item : topic.detail)
        {
            total += item.text.length();
            for (const auto& cell : item.columns)
                total += cell.length();
            for (const auto& row : item.rows)
                for (const auto& cell : row)
                    total += cell.length();
        }
        return total;
    };

    bool anyAudio = false;
    bool anyScore = false;
    for (const auto& topic : m7->lessons)
    {
        const int chars = detailChars (topic);
        check (chars >= content::minTopicChars,
               juce::String ("topic ") + topic.id + " has at least "
                   + juce::String (content::minPages) + " pages (" + juce::String (chars) + " chars)");

        int images = 0, tables = 0, audios = 0, scores = 0;
        for (const auto& item : topic.detail)
        {
            if (item.kind == ContentKind::image) ++images;
            else if (item.kind == ContentKind::table) ++tables;
            else if (item.kind == ContentKind::audio) ++audios;
            else if (item.kind == ContentKind::score) ++scores;
        }
        check (images >= 1, juce::String ("topic ") + topic.id + " has at least one image");
        check (tables >= 1, juce::String ("topic ") + topic.id + " has at least one table");
        check (scores >= 1, juce::String ("topic ") + topic.id + " has a score");
        anyAudio = anyAudio || audios > 0;
        anyScore = anyScore || scores > 0;
    }
    check (anyAudio, "module 7 demonstrates the material with audio (REQ-004)");
    check (anyScore, "module 7 has scores with their audio (REQ-004)");

    // Every diagram and score named by the content is embedded in the binary,
    // and every audio/score item actually carries notes to play.
    for (const auto& topic : m7->lessons)
        for (const auto& item : topic.detail)
        {
            if (item.kind == ContentKind::image || item.kind == ContentKind::score)
                check (content::diagramExists (item.imageName),
                       juce::String ("topic ") + topic.id + " references the image '"
                           + item.imageName + "'");
            if (item.kind == ContentKind::audio || item.kind == ContentKind::score)
            {
                check (! item.notes.empty(),
                       juce::String ("topic ") + topic.id + " has a playable example");
                for (const int midi : item.notes)
                    check (midi >= 0 && midi <= 127,
                           juce::String ("topic ") + topic.id + " example uses a valid MIDI note");
            }
        }

    // Content correctness (the review found audio that did not match the
    // notated score and a target the student could not pass). These assertions
    // check the actual musical content, not just its presence.

    // (a) A score's audio must be exactly what the score image notates, and an
    //     audio example that teaches an ascending stack/scale must sound
    //     ascending (its caption announces a scale/empilhamento).
    auto ascendingLine = [] (const std::vector<int>& notes)
    {
        for (size_t i = 1; i < notes.size(); ++i)
            if (notes[i] <= notes[i - 1])
                return false;
        return true;
    };

    const std::map<juce::String, std::vector<int>> scoreNotation {
        { "m7_partitura_tercas",      { 60, 64, 67, 71 } },                 // Cmaj7
        { "m7_partitura_quartal",     { 60, 65, 70, 75, 79 } },             // C F Bb Eb G
        { "m7_partitura_outros",      { 48, 55, 62, 69 } },                 // quintas
        { "m7_partitura_triade_meio", { 48, 55, 59, 62 } },                 // Cmaj9
        { "m7_partitura_familias",    { 50, 53, 57, 60, 64 } },             // Dm9
        { "m7_partitura_caged",       { 60, 62, 64, 65, 67, 69, 71, 72 } }, // C maior
        { "m7_partitura_dorico",      { 60, 62, 63, 65, 67, 69, 70, 72 } }, // dorico
        { "m7_partitura_sus",         { 60, 65, 67, 70 } },                 // C7sus4
        { "m7_partitura_alterado",    { 60, 61, 63, 64, 66, 68, 70 } },     // alterado
        { "m7_partitura_vamp_modal",  { 60, 62, 63, 65, 67, 69, 70, 72 } }, // dorico
    };

    int scoresChecked = 0;
    for (const auto& topic : m7->lessons)
        for (const auto& item : topic.detail)
        {
            if (item.kind == ContentKind::score)
            {
                const auto it = scoreNotation.find (item.imageName);
                check (it != scoreNotation.end(),
                       "score " + item.imageName + " is known to the content test");
                if (it != scoreNotation.end())
                    check (item.notes == it->second,
                           "score " + item.imageName + " audio matches the notated image");
                ++scoresChecked;
            }
            else if (item.kind == ContentKind::audio)
            {
                if (item.text.containsIgnoreCase ("escala")
                    || item.text.containsIgnoreCase ("empilhamento"))
                    check (ascendingLine (item.notes),
                           "ascending example '" + item.text.substring (0, 24) + "...' rises");
            }
        }
    check (scoresChecked >= 10, "module 7 has all ten scores checked for notation");

    // (b) A scale exercise's target is the correct ascending sequence, and (c)
    //     playing that sequence correctly must pass the real evaluator (this is
    //     the regression for EX-7.G.2, which failed with matched=7/8).
    const std::map<juce::String, std::vector<int>> scaleTargets {
        { "EX-7.F.2", { 60, 62, 64, 65, 67, 69, 71, 72 } }, // C maior
        { "EX-7.F.3", { 62, 64, 65, 67, 69, 71, 72, 74 } }, // D dorico (no tom)
        { "EX-7.G.2", { 60, 62, 63, 65, 67, 69, 70, 72 } }, // C dorico
        { "EX-7.G.3", { 60, 62, 64, 66, 67, 69, 71, 72 } }, // C lidio
    };

    for (const auto& e : m7->exercises)
    {
        const auto it = scaleTargets.find (e.id);
        if (it == scaleTargets.end())
            continue;

        std::vector<int> actual;
        for (const auto& t : e.targets)
            actual.push_back (t.midi);
        check (actual == it->second, "exercise " + e.id + " target is the correct ascending scale");

        std::vector<course::NoteEvent> played;
        double t = 0.0;
        for (const int midi : it->second)
        {
            played.push_back ({ t, midi, 0.0f });
            t += 0.4;
        }
        const auto result = course::evaluator::evaluateSequence (e.targets, played);
        check (result.passed,
               "playing " + e.id + " correctly passes the evaluator (matched="
                   + juce::String (result.matched) + "/" + juce::String (result.total) + ")");
    }

    // The module cites >=1 pattern and >=1 guitarist (REQ-007, REQ-010).
    check (m7->practice.patternId.isNotEmpty(), "module 7 cites a pattern");
    check (! m7->practice.guitarists.isEmpty(), "module 7 cites at least one guitarist");

    // Curated apostilas (REQ-006, CM-012).
    check (m7->sources.size() >= 1, "module 7 cites its curated apostilas");

    // The gate closes the module as a II–V–I on the grid (REQ-009).
    bool hasGate = false;
    for (const auto& e : m7->exercises)
        if (e.isGate)
        {
            hasGate = true;
            check (e.chordProgression.size() == 4, "module 7 gate has four chords");
            check (e.chordProgression.front() == std::vector<int> ({ 2, 5, 9, 0 }),
                   "module 7 gate opens on Dm7 (the II of the II–V–I)");
        }
    check (hasGate, "module 7 has a gate exercise");

    // findModule(7) returns the implemented module, and the catalogue lists
    // each number once (generic rule; parallel module branches add 3..6, 8..20).
    check (ModuleCatalog::findModule (7) != nullptr && ModuleCatalog::findModule (7)->implemented,
           "findModule(7) returns an implemented module");
    const auto& modules = ModuleCatalog::getModules();
    int seen7 = 0;
    for (const auto& m : modules)
        if (m.number == 7)
            ++seen7;
    check (seen7 == 1, "module 7 appears exactly once in the catalogue");
}

// Module 8 — Etapa 8 (dominantes, cadências e substituições harmônicas). It must
// follow the same shape as module 2: explanation (>=5 pages per topic) with
// images, tables, audio and scores with audio, 3..5 exercises per topic, and
// part of the exercises played on the instrument and verified by the app.
void testModule8()
{
    std::cout << "Module8\n";
    using namespace cursomusica;

    const auto* m8 = ModuleCatalog::findModule (8);
    check (m8 != nullptr, "module 8 exists");
    if (m8 == nullptr)
        return;

    check (m8->implemented, "module 8 is implemented");
    check (m8->number == 8, "module 8 has number 8");
    check (m8->usesTempo, "module 8 uses a BPM target");
    check (m8->targetBpm == 88, "module 8 target BPM is 88 (MUSIC.md)");
    check (m8->level == 4, "module 8 is level 4 (MUSIC.md)");
    check (m8->lessons.size() == 10, "module 8 has ten topics (A..J)");
    check (m8->exercises.size() >= 30, "module 8 lists a full exercise set");

    // Every topic A..J has 3..5 exercises (client: "de 3 a 5 exercícios por tópico").
    for (const auto& topic : m8->lessons)
    {
        int count = 0;
        for (const auto& e : m8->exercises)
            if (e.lessonId == topic.id)
                ++count;
        check (count >= 3, juce::String ("topic ") + topic.id + " has at least three exercises");
        check (count <= 5, juce::String ("topic ") + topic.id + " has at most five exercises");
    }

    // Every exercise is tied to a topic and its id follows EX-8.<topico>.<n>.
    for (const auto& e : m8->exercises)
    {
        check (e.lessonId.isNotEmpty(), "exercise " + e.id + " is tied to a topic");
        if (! e.isGate)
            check (e.id.startsWith ("EX-8."), "exercise " + e.id + " follows EX-8.<topico>.<n>");
    }

    // Part of the exercises is played on the instrument and verified by the
    // detector: at least one playable exercise per topic (client request).
    // Playable = chord montage (chordPitchClasses), progression (chordProgression),
    // ordered notes (targets) or interval (interval.semitones).
    juce::StringArray playableTopics;
    for (const auto& e : m8->exercises)
        if (e.lessonId.isNotEmpty()
            && (! e.chordPitchClasses.empty() || ! e.chordProgression.empty()
                || ! e.targets.empty() || e.interval.semitones > 0))
            playableTopics.addIfNotAlreadyThere (e.lessonId);
    for (const auto& topic : { "A", "B", "C", "D", "E", "F", "G", "H", "I", "J" })
        check (playableTopics.contains (topic),
               juce::String ("topic ") + topic + " has a playable exercise");

    // The chord montage exercises carry real pitch classes and are not grid-gated;
    // every pitch class is a valid chromatic value.
    int chordMontages = 0;
    for (const auto& e : m8->exercises)
        if (! e.chordPitchClasses.empty())
        {
            ++chordMontages;
            check (! e.usesGrid, "chord exercise " + e.id + " is not grid-gated");
            for (const int pc : e.chordPitchClasses)
                check (pc >= 0 && pc <= 11, "chord exercise " + e.id + " uses a valid pitch class");
        }
    check (chordMontages >= 8, "module 8 asks the student to montage several chords");

    // The progressions carry ordered chords with valid pitch classes.
    int progressions = 0;
    for (const auto& e : m8->exercises)
        if (! e.chordProgression.empty())
        {
            ++progressions;
            check (e.chordProgression.size() >= 3, "progression " + e.id + " has at least three chords");
            for (const auto& chord : e.chordProgression)
                for (const int pc : chord)
                    check (pc >= 0 && pc <= 11, "progression " + e.id + " uses a valid pitch class");
        }
    check (progressions >= 5, "module 8 asks the student to play several progressions");

    // Explanation: >=5 pages per topic, at least one table and one image, and
    // the media the client asked for (images, audio, scores with audio).
    auto detailChars = [] (const LessonBlock& topic)
    {
        int total = 0;
        for (const auto& item : topic.detail)
        {
            total += item.text.length();
            for (const auto& cell : item.columns)
                total += cell.length();
            for (const auto& row : item.rows)
                for (const auto& cell : row)
                    total += cell.length();
        }
        return total;
    };

    bool anyAudio = false;
    bool anyScore = false;
    for (const auto& topic : m8->lessons)
    {
        const int chars = detailChars (topic);
        check (chars >= content::minTopicChars,
               juce::String ("topic ") + topic.id + " has at least "
                   + juce::String (content::minPages) + " pages (" + juce::String (chars) + " chars)");

        int images = 0, tables = 0, audios = 0, scores = 0;
        for (const auto& item : topic.detail)
        {
            if (item.kind == ContentKind::image) ++images;
            else if (item.kind == ContentKind::table) ++tables;
            else if (item.kind == ContentKind::audio) ++audios;
            else if (item.kind == ContentKind::score) ++scores;
        }
        check (images >= 1, juce::String ("topic ") + topic.id + " has at least one image");
        check (tables >= 1, juce::String ("topic ") + topic.id + " has at least one table");
        anyAudio = anyAudio || audios > 0;
        anyScore = anyScore || scores > 0;
    }
    check (anyAudio, "module 8 demonstrates the harmony with audio (REQ-004)");
    check (anyScore, "module 8 has scores with their audio (REQ-004)");

    // Every diagram and score named by the content is embedded in the binary,
    // and every audio/score item actually carries notes to play.
    for (const auto& topic : m8->lessons)
        for (const auto& item : topic.detail)
        {
            if (item.kind == ContentKind::image || item.kind == ContentKind::score)
                check (content::diagramExists (item.imageName),
                       juce::String ("topic ") + topic.id + " references the image '"
                           + item.imageName + "'");
            if (item.kind == ContentKind::audio || item.kind == ContentKind::score)
            {
                check (! item.notes.empty(),
                       juce::String ("topic ") + topic.id + " has a playable example");
                for (const int midi : item.notes)
                    check (midi >= 0 && midi <= 127,
                           juce::String ("topic ") + topic.id + " example uses a valid MIDI note");
            }
        }

    // QA: every score must sound what it writes. The diagram is a fixed image, so
    // the only way to keep the image and the audio in sync is to pin the notes
    // each score image is allowed to carry; if the audio diverges from the
    // written score, this fails (the review caught a score whose image was a
    // II-V-I menor while the audio played FM7 -> Fm7 -> C). Pitch classes are
    // compared, not absolute octaves, because guitar music is notated an octave
    // above the sounding pitch.
    {
        auto pitchClasses = [] (const std::vector<int>& midis)
        {
            std::vector<int> pcs;
            for (const int midi : midis)
                pcs.push_back (music::pitchClassOf (midi));
            return pcs;
        };

        const std::map<juce::String, std::vector<int>> expected = {
            // arpejo de G7 (V7 de Do): G-B-D-F
            { "m8_partitura_v7",           { 7, 11, 2, 5 } },
            // arpejo de D7 (V7/V de Do): D-F#-A-C
            { "m8_partitura_v7_do_v",      { 2, 6, 9, 0 } },
            // G7 alterado (b5 e b9): G-B-Db-F-Ab
            { "m8_partitura_alterado",     { 7, 11, 1, 5, 8 } },
            // arpejo de Db7 (SubV7 de Do): Db-F-Ab-Cb(=B)
            { "m8_partitura_subv7",        { 1, 5, 8, 11 } },
            // II-V-I maior (Dm7 - G7 - CM7): D-F-A-C / G-B-D-F / C-E-G
            { "m8_partitura_ii_v_i",       { 2, 5, 9, 0, 7, 11, 2, 5, 0, 4, 7 } },
            // II-V-I menor (Dm7b5 - G7 - Cm7): D-F-Ab-C / G-B-D-F / C-Eb-G
            { "m8_partitura_ii_v_i_menor", { 2, 5, 8, 0, 7, 11, 2, 5, 0, 3, 7 } },
            // FM7 - Fm7 - C (iv menor emprestado): F-A-C-E / F-Ab-C-Eb / C-E-G
            { "m8_partitura_iv_menor",     { 5, 9, 0, 4, 5, 8, 0, 3, 0, 4, 7 } },
        };

        int scoresChecked = 0;
        for (const auto& topic : m8->lessons)
            for (const auto& item : topic.detail)
                if (item.kind == ContentKind::score)
                {
                    ++scoresChecked;
                    const auto it = expected.find (item.imageName);
                    check (it != expected.end(),
                           juce::String ("topic ") + topic.id + " score '"
                               + item.imageName + "' has a pinned expected audio");
                    if (it != expected.end())
                        check (pitchClasses (item.notes) == it->second,
                               juce::String ("topic ") + topic.id + " score '"
                                   + item.imageName + "' plays exactly what the score writes");
                }
        check (scoresChecked >= 10, "module 8 has at least one score per topic with audio");
    }

    // QA (review round 2): a theory table must agree with the scale it describes.
    // This pins the minor-field table of topic H: each chord symbol in the
    // Natural/Harmônica/Melódica columns must be the diatonic seventh chord of
    // that scale. Without it the table can teach chords that do not exist in the
    // scale it just defined (the review found Ab7M#5 / Bdim7 in the melodic
    // column). Chord symbols are parsed to pitch-class sets and compared.
    {
        using Pcs = std::vector<int>;
        auto chordPcs = [] (const juce::String& symbol) -> Pcs
        {
            const auto s = symbol.trim();
            if (s.isEmpty())
                return {};
            int pc = -1;
            switch (s[0])
            {
                case 'C': pc = 0;  break;
                case 'D': pc = 2;  break;
                case 'E': pc = 4;  break;
                case 'F': pc = 5;  break;
                case 'G': pc = 7;  break;
                case 'A': pc = 9;  break;
                case 'B': pc = 11; break;
                default: return {};
            }
            int i = 1;
            while (i < s.length())
            {
                const auto c = s[i];
                if (c == '#')      { ++pc; ++i; }
                else if (c == 'b') { --pc; ++i; }
                else break;
            }
            const auto quality = s.substring (i);
            Pcs intervals;
            if (quality == "m7M")        intervals = { 0, 3, 7, 11 };
            else if (quality == "m7")    intervals = { 0, 3, 7, 10 };
            else if (quality == "m7b5")  intervals = { 0, 3, 6, 10 };
            else if (quality == "7M#5")  intervals = { 0, 4, 8, 11 };
            else if (quality == "7M")    intervals = { 0, 4, 7, 11 };
            else if (quality == "7")     intervals = { 0, 4, 7, 10 };
            else if (quality == "dim7")  intervals = { 0, 3, 6, 9 };
            else return {};
            Pcs out;
            for (const int iv : intervals)
                out.push_back (((pc + iv) % 12 + 12) % 12);
            std::sort (out.begin(), out.end());
            return out;
        };

        // C minor: natural, harmonic and melodic scales.
        const Pcs natural  = { 0, 2, 3, 5, 7, 8, 10 };
        const Pcs harmonic = { 0, 2, 3, 5, 7, 8, 11 };
        const Pcs melodic  = { 0, 2, 3, 5, 7, 9, 11 };
        auto diatonic = [] (const Pcs& scale)
        {
            std::vector<Pcs> chords;
            for (std::size_t i = 0; i < 7; ++i)
            {
                Pcs c;
                for (const int step : { 0, 2, 4, 6 })
                    c.push_back (scale[(i + (std::size_t) step) % 7]);
                std::sort (c.begin(), c.end());
                chords.push_back (c);
            }
            return chords;
        };
        const auto natChords = diatonic (natural);
        const auto harChords = diatonic (harmonic);
        const auto melChords = diatonic (melodic);

        int minorTables = 0;
        for (const auto& topic : m8->lessons)
            for (const auto& item : topic.detail)
                if (item.kind == ContentKind::table && item.columns.size() == 4
                    && item.columns[0] == "Grau" && item.columns[1] == "Natural"
                    && item.columns[2] == "Harmônica" && item.columns[3] == "Melódica")
                {
                    ++minorTables;
                    int row = 0;
                    for (const auto& r : item.rows)
                    {
                        if (row >= 7 || r.size() < 4)
                            break;
                        const std::size_t idx = (std::size_t) row;
                        auto verify = [&] (int col, const Pcs& chord)
                        {
                            check (chordPcs (r[(std::size_t) col]) == chord,
                                   juce::String ("topic ") + topic.id + " minor-field row "
                                       + r[0] + " column " + item.columns[(std::size_t) col] + " = "
                                       + r[(std::size_t) col] + " is the diatonic seventh chord of the scale");
                        };
                        verify (1, natChords[idx]);
                        verify (2, harChords[idx]);
                        verify (3, melChords[idx]);
                        ++row;
                    }
                }
        check (minorTables >= 1, "module 8 has the minor-field comparison table");
    }

    // The module cites >=1 pattern and >=1 guitarist (REQ-007, REQ-010).
    check (m8->practice.patternId.isNotEmpty(), "module 8 cites a pattern");
    check (! m8->practice.guitarists.isEmpty(), "module 8 cites at least one guitarist");
    check (! m8->sources.isEmpty(), "module 8 cites curated sources (REQ-006)");

    // The gate closes the module as a II-V-I maior on the grid (REQ-009).
    bool hasGate = false;
    for (const auto& e : m8->exercises)
        if (e.isGate)
        {
            hasGate = true;
            check (e.chordProgression.size() == 3, "module 8 gate has three chords (II-V-I)");
            check (e.chordProgression.front() == std::vector<int> ({ 2, 5, 9, 0 }),
                   "module 8 gate opens on Dm7 (ii)");
            check (e.chordProgression.back() == std::vector<int> ({ 0, 4, 7, 11 }),
                   "module 8 gate closes on CM7 (I)");
            check (e.usesGrid, "module 8 gate is graded on the grid");
        }
    check (hasGate, "module 8 has a gate exercise");

    // End-to-end check of the gate spec: the II-V-I maior played in order, on
    // the grid, passes the evaluator (accuracy and alignment gates).
    {
        const Exercise* gate = nullptr;
        for (const auto& e : m8->exercises)
            if (e.isGate) gate = &e;
        check (gate != nullptr, "module 8 gate exercise is available");

        if (gate != nullptr)
        {
            course::PracticeSession session;
            session.start (*gate, m8->targetBpm, m8->onGridTarget);
            const double beat = 60.0 / (double) m8->targetBpm;
            session.consume ({
                { 0.0 * beat, 50, 0.0f }, { 0.0 * beat, 53, 0.0f },   // Dm7: D F A C
                { 0.0 * beat, 57, 0.0f }, { 0.0 * beat, 60, 0.0f },
                { 1.0 * beat, 55, 0.0f }, { 1.0 * beat, 59, 0.0f },   // G7: G B D F
                { 1.0 * beat, 62, 0.0f }, { 1.0 * beat, 65, 0.0f },
                { 2.0 * beat, 60, 0.0f }, { 2.0 * beat, 64, 0.0f },   // CM7: C E G B
                { 2.0 * beat, 67, 0.0f }, { 2.0 * beat, 71, 0.0f },
            });
            session.finish();
            const auto& state = session.getState();
            check (state.matched == 3, "module 8 gate recognises the three chords in order");
            check (state.passed, "module 8 gate passes the II-V-I maior on the grid");
        }
    }
}

// Module 9 — Etapa 9: harmonia avançada e estruturas especiais. Mirrors
// testModule2: topics, 3..5 exercises per topic, id shape, >=5 pages, media
// (images, tables, audio and scores with audio), playable exercises the app
// verifies by recognising notes, and the gate on the grid.
void testModule9()
{
    std::cout << "Module9\n";
    using namespace cursomusica;

    const auto* m9 = ModuleCatalog::findModule (9);
    check (m9 != nullptr, "module 9 exists");
    if (m9 == nullptr)
        return;

    check (m9->implemented, "module 9 is implemented");
    check (m9->number == 9, "module 9 has number 9");
    check (m9->usesTempo, "module 9 uses a BPM target");
    check (m9->targetBpm == 92, "module 9 target BPM is 92 (MUSIC.md)");
    check (m9->level == 4, "module 9 is level 4 (MUSIC.md)");
    check (m9->lessons.size() == 9, "module 9 has nine topics (A..I)");
    check (m9->lessons.front().id == "A" && m9->lessons.back().id == "I",
           "module 9 topics run A..I in order");
    check (m9->exercises.size() >= 27, "module 9 lists a full exercise set");

    // Every topic A..I has 3..5 exercises (client: "de 3 a 5 exercícios por tópico").
    for (const auto& topic : m9->lessons)
    {
        int count = 0;
        for (const auto& e : m9->exercises)
            if (e.lessonId == topic.id)
                ++count;
        check (count >= 3, juce::String ("topic ") + topic.id + " has at least three exercises");
        check (count <= 5, juce::String ("topic ") + topic.id + " has at most five exercises");
    }

    // Every exercise is tied to a topic and its id follows EX-9.<topico>.<n>.
    for (const auto& e : m9->exercises)
    {
        check (e.lessonId.isNotEmpty(), "exercise " + e.id + " is tied to a topic");
        if (! e.isGate)
            check (e.id.startsWith ("EX-9."), "exercise " + e.id + " follows EX-9.<topico>.<n>");
    }

    // Part of the exercises is played on the instrument and verified by the
    // detector: every topic owns at least one playable exercise (quiz, chord,
    // progression or interval the evaluator understands).
    juce::StringArray playableTopics;
    for (const auto& e : m9->exercises)
    {
        const bool playable = e.isQuiz() || ! e.targets.empty() || ! e.chordPitchClasses.empty()
                                || ! e.chordProgression.empty() || e.interval.semitones > 0;
        if (playable && e.lessonId.isNotEmpty())
            playableTopics.addIfNotAlreadyThere (e.lessonId);
    }
    for (const auto& topic : { "A", "B", "C", "D", "E", "F", "G", "H", "I" })
        check (playableTopics.contains (topic),
               juce::String ("topic ") + topic + " has a verifiable exercise");

    // An interval exercise must not gate on the grid, and its distance is valid.
    for (const auto& e : m9->exercises)
        if (e.interval.semitones > 0)
        {
            check (! e.usesGrid, "interval exercise " + e.id + " is not grid-gated");
            check (e.interval.repeats >= 1, "interval exercise " + e.id + " asks for at least one repeat");
            check (e.interval.semitones >= 1 && e.interval.semitones <= 12,
                   "interval exercise " + e.id + " has a valid semitone distance");
        }

    // Chord / progression exercises must not gate on the grid either (they are
    // recognition exercises), and they carry a spec the evaluator understands.
    for (const auto& e : m9->exercises)
        if (! e.isGate && (! e.chordPitchClasses.empty() || ! e.chordProgression.empty()))
        {
            check (! e.usesGrid, "recognition exercise " + e.id + " is not grid-gated");
            for (const int pc : e.chordPitchClasses)
                check (pc >= 0 && pc < 12, "chord exercise " + e.id + " uses a valid pitch class");
            for (const auto& chord : e.chordProgression)
                for (const int pc : chord)
                    check (pc >= 0 && pc < 12, "progression " + e.id + " uses a valid pitch class");
        }

    // Explanation: >=5 pages per topic, at least one table and one image, and
    // the media the client asked for (images, audio, scores with audio).
    auto detailChars = [] (const LessonBlock& topic)
    {
        int total = 0;
        for (const auto& item : topic.detail)
        {
            total += item.text.length();
            for (const auto& cell : item.columns)
                total += cell.length();
            for (const auto& row : item.rows)
                for (const auto& cell : row)
                    total += cell.length();
        }
        return total;
    };

    bool anyAudio = false;
    bool anyScore = false;
    for (const auto& topic : m9->lessons)
    {
        const int chars = detailChars (topic);
        check (chars >= content::minTopicChars,
               juce::String ("topic ") + topic.id + " has at least "
                   + juce::String (content::minPages) + " pages (" + juce::String (chars) + " chars)");

        int images = 0, tables = 0, audios = 0, scores = 0;
        for (const auto& item : topic.detail)
        {
            if (item.kind == ContentKind::image) ++images;
            else if (item.kind == ContentKind::table) ++tables;
            else if (item.kind == ContentKind::audio) ++audios;
            else if (item.kind == ContentKind::score) ++scores;
        }
        check (images >= 1, juce::String ("topic ") + topic.id + " has at least one image");
        check (tables >= 1, juce::String ("topic ") + topic.id + " has at least one table");
        anyAudio = anyAudio || audios > 0;
        anyScore = anyScore || scores > 0;
    }
    check (anyAudio, "module 9 demonstrates the structures with audio (REQ-004)");
    check (anyScore, "module 9 has scores with their audio (REQ-004)");

    // Every diagram and score named by the content is embedded in the binary,
    // and every audio/score item actually carries notes to play.
    for (const auto& topic : m9->lessons)
        for (const auto& item : topic.detail)
        {
            if (item.kind == ContentKind::image || item.kind == ContentKind::score)
                check (content::diagramExists (item.imageName),
                       juce::String ("topic ") + topic.id + " references the image '"
                           + item.imageName + "'");
            if (item.kind == ContentKind::audio || item.kind == ContentKind::score)
            {
                check (! item.notes.empty(),
                       juce::String ("topic ") + topic.id + " has a playable example");
                for (const int midi : item.notes)
                    check (midi >= 0 && midi <= 127,
                           juce::String ("topic ") + topic.id + " example uses a valid MIDI note");
            }

            // A score must play exactly what its image draws (REQ-004): the notes
            // of the score item are compared with the notes the diagram tool
            // recorded for that image (Source/Course/Content/ScoreNotes.h).
            if (item.kind == ContentKind::score)
            {
                const content::scoreNotes::Entry* drawn = nullptr;
                for (const auto& e : content::scoreNotes::all())
                    if (item.imageName == e.stem)
                        drawn = &e;
                check (drawn != nullptr,
                       juce::String ("score '") + item.imageName + "' has a recorded score image");
                if (drawn != nullptr)
                    check (drawn->notes == item.notes,
                           juce::String ("score '") + item.imageName
                               + "' plays exactly the notes its image draws");
            }
        }

    // A dominant chord the content calls "7" must carry its minor seventh. D7 is
    // D-F#-A-C (2-6-9-0), never the bare triad D-F#-A (2-6-9). This is the bug
    // the panel caught: the test now pins the seventh.
    for (const auto& e : m9->exercises)
        if (e.id == "EX-9.H.3")
        {
            check (std::find (e.chordPitchClasses.begin(), e.chordPitchClasses.end(), 0)
                       != e.chordPitchClasses.end(),
                   "EX-9.H.3 (D7) includes the minor seventh (C = 0)");
            check (e.chordPitchClasses.size() == 4,
                   "EX-9.H.3 (D7) is a four-note dominant chord");
        }
    for (const auto& e : m9->exercises)
        if (e.id == "EX-9.H.2")
        {
            const auto& prog = e.chordProgression;
            check (prog.size() == 4, "EX-9.H.2 is a four-chord progression");
            check (std::find (prog[2].begin(), prog[2].end(), 0) != prog[2].end(),
                   "EX-9.H.2 secondary dominant D7 includes the minor seventh (C = 0)");
        }

    // The module cites >=1 pattern and >=1 guitarist (REQ-007, REQ-010).
    check (m9->practice.patternId.isNotEmpty(), "module 9 cites a pattern");
    check (! m9->practice.guitarists.isEmpty(), "module 9 cites at least one guitarist");
    check (m9->sources.size() >= 1, "module 9 cites its curated apostilas");

    // The gate closes the module on the grid: a turnaround built from the
    // material of the module (REQ-009).
    bool hasGate = false;
    for (const auto& e : m9->exercises)
        if (e.isGate)
        {
            hasGate = true;
            check (e.chordProgression.size() == 4, "module 9 gate has four chords");
            check (e.chordProgression.front() == std::vector<int> ({ 0, 4, 7 }),
                   "module 9 gate opens on C major");
        }
    check (hasGate, "module 9 has a gate exercise");

    // The registry shape holds with module 9 implemented.
    checkModuleCatalogShape (ModuleCatalog::getModules());
}

// Module 10 — Etapa 10 (análise harmônica, verticalização e reharmonização).
// Same shape as module 2: >=5 pages per topic with images, tables, audio and
// scores, 3..5 exercises per topic, and part of the exercises played on the
// instrument and verified by the app.
void testModule10()
{
    std::cout << "Module10\n";
    using namespace cursomusica;

    const auto* m10 = ModuleCatalog::findModule (10);
    check (m10 != nullptr, "module 10 exists");
    if (m10 == nullptr)
        return;

    check (m10->implemented, "module 10 is implemented");
    check (m10->number == 10, "module 10 has number 10");
    check (m10->usesTempo, "module 10 uses a BPM target");
    check (m10->targetBpm == 96, "module 10 target BPM is 96 (MUSIC.md)");
    check (m10->onGridTarget > 0.81f && m10->onGridTarget < 0.83f,
           "module 10 on_grid_ratio target is 0.82 (MUSIC.md)");
    check (m10->lessons.size() == 10, "module 10 has ten topics (A..J)");
    check (m10->lessons.front().id == "A" && m10->lessons.back().id == "J",
           "module 10 topics run A..J in order");
    check (m10->exercises.size() >= 30, "module 10 lists a full exercise set");

    // Every topic A..J has 3..5 exercises (client: "de 3 a 5 exercícios por tópico").
    for (const auto& topic : m10->lessons)
    {
        int count = 0;
        for (const auto& e : m10->exercises)
            if (e.lessonId == topic.id)
                ++count;
        check (count >= 3, juce::String ("topic ") + topic.id + " has at least three exercises");
        check (count <= 5, juce::String ("topic ") + topic.id + " has at most five exercises");
    }

    // Every exercise is tied to a topic and its id follows EX-10.<topico>.<n>.
    for (const auto& e : m10->exercises)
    {
        check (e.lessonId.isNotEmpty(), "exercise " + e.id + " is tied to a topic");
        if (! e.isGate)
            check (e.id.startsWith ("EX-10."), "exercise " + e.id + " follows EX-10.<topico>.<n>");
    }

    // Part of the exercises is played on the instrument and verified by the app:
    // every topic must own a playable exercise (quiz, chord spec or target).
    juce::StringArray playableTopics;
    for (const auto& e : m10->exercises)
    {
        const bool playable = e.isQuiz() || ! e.targets.empty() || ! e.chordPitchClasses.empty()
                                || ! e.chordProgression.empty();
        if (playable && e.lessonId.isNotEmpty() && ! playableTopics.contains (e.lessonId))
            playableTopics.add (e.lessonId);
    }
    for (const auto& topic : { "A", "B", "C", "D", "E", "F", "G", "H", "I", "J" })
        check (playableTopics.contains (topic),
               juce::String ("topic ") + topic + " has an executable exercise");

    // Chord-based exercises must not gate on the grid (they are about harmony,
    // not tempo), except the gate itself.
    for (const auto& e : m10->exercises)
        if ((! e.chordProgression.empty() || ! e.chordPitchClasses.empty()) && ! e.isGate)
            check (! e.usesGrid, "chord exercise " + e.id + " is not grid-gated");

    // Explanation: >=5 pages per topic, at least one table and one image, and the
    // media the client asked for (images, audio, scores with audio).
    auto detailChars = [] (const LessonBlock& topic)
    {
        int total = 0;
        for (const auto& item : topic.detail)
        {
            total += item.text.length();
            for (const auto& cell : item.columns)
                total += cell.length();
            for (const auto& row : item.rows)
                for (const auto& cell : row)
                    total += cell.length();
        }
        return total;
    };

    bool anyAudio = false;
    bool anyScore = false;
    for (const auto& topic : m10->lessons)
    {
        const int chars = detailChars (topic);
        check (chars >= content::minTopicChars,
               juce::String ("topic ") + topic.id + " has at least "
                   + juce::String (content::minPages) + " pages (" + juce::String (chars) + " chars)");

        int images = 0, tables = 0, audios = 0, scores = 0;
        for (const auto& item : topic.detail)
        {
            if (item.kind == ContentKind::image) ++images;
            else if (item.kind == ContentKind::table) ++tables;
            else if (item.kind == ContentKind::audio) ++audios;
            else if (item.kind == ContentKind::score) ++scores;
        }
        check (images >= 1, juce::String ("topic ") + topic.id + " has at least one image");
        check (tables >= 1, juce::String ("topic ") + topic.id + " has at least one table");
        anyAudio = anyAudio || audios > 0;
        anyScore = anyScore || scores > 0;
    }
    check (anyAudio, "module 10 demonstrates harmony with audio (REQ-004)");
    check (anyScore, "module 10 has scores with their audio (REQ-004)");

    // Every diagram and score named by the content is embedded in the binary,
    // and every audio/score item actually carries notes to play.
    for (const auto& topic : m10->lessons)
        for (const auto& item : topic.detail)
        {
            if (item.kind == ContentKind::image || item.kind == ContentKind::score)
                check (content::diagramExists (item.imageName),
                       juce::String ("topic ") + topic.id + " references the image '"
                           + item.imageName + "'");
            if (item.kind == ContentKind::audio || item.kind == ContentKind::score)
            {
                check (! item.notes.empty(),
                       juce::String ("topic ") + topic.id + " has a playable example");
                for (const int midi : item.notes)
                    check (midi >= 0 && midi <= 127,
                           juce::String ("topic ") + topic.id + " example uses a valid MIDI note");
            }
        }

    // The turnaround score must spell A7, not Am7: its audio has to contain the
    // C# (the major third of A7). Without it the printed score would teach the
    // wrong note (panel finding R2-1).
    bool foundTurnaround = false;
    for (const auto& topic : m10->lessons)
        for (const auto& item : topic.detail)
            if (item.kind == ContentKind::score
                && item.imageName == "m10_partitura_turnaround")
            {
                foundTurnaround = true;
                bool hasCSharp = false;
                for (const int midi : item.notes)
                    if (midi % 12 == 1)
                        hasCSharp = true;
                check (hasCSharp, "the turnaround score spells A7 with its C# (not Am7)");
            }
    check (foundTurnaround, "module 10 carries the turnaround score");

    // The module cites >=1 pattern and >=1 guitarist (REQ-007, REQ-010).
    check (m10->practice.patternId.isNotEmpty(), "module 10 cites a pattern");
    check (! m10->practice.guitarists.isEmpty(), "module 10 cites at least one guitarist");
    check (! m10->sources.isEmpty(), "module 10 cites its curated apostilas (REQ-006)");

    // The gate closes the module as a reharmonised ii–V–I on the grid (REQ-009).
    // Every chord is checked, not just the first and last: the tritone
    // substitution (Db7) must carry Cb (= 11), not C (= 0), or a student who
    // plays the correct chord would be failed (panel finding F1).
    const std::vector<std::vector<int>> gateChords {
        { 2, 5, 9, 0 },    // Dm7
        { 9, 1, 4, 7 },    // A7 (dominante secundário)
        { 2, 5, 9, 0 },    // Dm7
        { 1, 5, 8, 11 },   // Db7 (subV: Db–F–Ab–Cb)
        { 0, 4, 7, 11 },   // C7M (alvo)
    };
    bool hasGate = false;
    for (const auto& e : m10->exercises)
        if (e.isGate)
        {
            hasGate = true;
            check (e.chordProgression == gateChords, "module 10 gate spells every chord correctly");
            check (e.usesGrid, "module 10 gate is graded against the grid");
        }
    check (hasGate, "module 10 has a gate exercise");

    // The tritone-substitution exercises must spell Db7 with Cb (= 11). A wrong
    // spelling here would fail a student who plays the chord correctly (F1).
    int subVCount = 0;
    for (const auto& e : m10->exercises)
        for (const auto& chord : e.chordProgression)
            if (chord == std::vector<int> ({ 1, 5, 8, 11 }))
                ++subVCount;
    check (subVCount >= 4, "the Db7 (subV) is spelled correctly in every exercise");

    // No exercise may contain the mis-spelled Db7M (C instead of Cb).
    for (const auto& e : m10->exercises)
        for (const auto& chord : e.chordProgression)
            check (chord != std::vector<int> ({ 1, 5, 8, 0 }),
                   "no exercise spells Db7 as Db7M (" + e.id + ")");
}

// Module 11 — Etapa 11 (referências de escalas e domínio do braço). It follows
// the module pattern (>=5 pages per topic, images, tables, audio and scores with
// audio) but with two client requirements on top: every topic carries a lick,
// and the topic's exercises oblige the student to play it. Module 11 has no
// quizzes — every exercise is played and verified by the app — and it is the
// first module with improvisation evaluation (REQ-011/REQ-012).
void testModule11()
{
    std::cout << "Module11\n";
    using namespace cursomusica;

    const auto* m11 = ModuleCatalog::findModule (11);
    check (m11 != nullptr, "module 11 exists");
    if (m11 == nullptr)
        return;

    check (m11->implemented, "module 11 is implemented");
    check (m11->number == 11, "module 11 has number 11");
    check (m11->usesTempo, "module 11 uses a BPM target");
    check (m11->targetBpm == 100, "module 11 target BPM is 100 (MUSIC.md)");
    check (m11->level == 5, "module 11 is level 5 (MUSIC.md)");
    check (m11->onGridTarget > 0.81f && m11->onGridTarget < 0.83f,
           "module 11 on_grid_ratio target is 0.82 (MUSIC.md)");
    check (m11->lessons.size() == 10, "module 11 has ten topics (A..J)");
    check (m11->lessons.front().id == "A" && m11->lessons.back().id == "J",
           "module 11 topics run A..J in order");

    // One lick per topic (client: "cada tópico deve ter um lick"). The lick
    // carries notes (the app plays and expects them) and cites a guitarist and a
    // pattern (REQ-007, REQ-010).
    check (m11->licks.size() == 10, "module 11 has one lick per topic");
    for (const auto& topic : m11->lessons)
    {
        const Lick* found = nullptr;
        for (const auto& l : m11->licks)
            if (l.id == juce::String ("LK-11.") + topic.id)
                found = &l;
        check (found != nullptr, juce::String ("topic ") + topic.id + " has a lick");
        if (found != nullptr)
        {
            check (! found->notes.empty(),
                   juce::String ("lick ") + found->id + " carries notes to play");
            check (found->guitarist.isNotEmpty(),
                   juce::String ("lick ") + found->id + " cites a guitarist (REQ-007)");
            check (found->patternId.isNotEmpty(),
                   juce::String ("lick ") + found->id + " cites a pattern (REQ-010)");

            // The card prints the pattern id beside the phrase, so the phrase
            // must actually carry that pattern's signature: a lick that cites
            // thirds while playing stepwise seconds teaches the wrong sound.
            check (course::patternSignatureHolds (found->patternId, found->notes),
                   juce::String ("lick ") + found->id + " plays the pattern it cites ("
                       + found->patternId + ")");
        }
    }

    // Every pattern id a lick cites exists in the catalogue (docs/MUSIC.md §1),
    // so the card never names an id the course does not define.
    {
        const juce::StringArray catalogue { "PTN-M-3", "PTN-M-4", "PTN-M-SCALE",
                                            "PTN-M-3rds", "PTN-M-4ths", "PTN-M-TRIQ",
                                            "PTN-M-P31", "PTN-M-SKIP", "PTN-M-REST",
                                            "PTN-A-TRIAD", "PTN-A-DROP2", "PTN-A-DROP3" };
        for (const auto& lick : m11->licks)
            check (catalogue.contains (lick.patternId),
                   juce::String ("lick ") + lick.id + " cites a catalogued pattern id");
    }

    // The tab is the written reading of the phrase: every fret it names, on the
    // string it names, must be exactly the note the app plays and expects. A tab
    // that disagrees with the audio teaches the wrong position.
    {
        const auto openStringMidi = [] (juce::juce_wchar name) -> int
        {
            switch (name)
            {
                case 'e': return 64;   // 1st string, high E
                case 'B': return 59;
                case 'G': return 55;
                case 'D': return 50;
                case 'A': return 45;
                case 'E': return 40;   // 6th string, low E
                default:  return -1;
            }
        };

        for (const auto& lick : m11->licks)
        {
            const auto tab = lick.tab.trim();
            check (tab.length() > 4 && tab[1] == '|',
                   juce::String ("lick ") + lick.id + " writes a single-string tab");
            if (tab.length() <= 4 || tab[1] != '|')
                continue;

            const int openMidi = openStringMidi (tab[0]);
            check (openMidi > 0, juce::String ("lick ") + lick.id + " names a real string");

            // "e|--5-7-8--|" -> { 5, 7, 8 }
            std::vector<int> frets;
            for (const auto& token : juce::StringArray::fromTokens (
                     tab.fromFirstOccurrenceOf ("|", false, false).replace ("|", "-"), "-", ""))
                if (token.isNotEmpty())
                    frets.push_back (token.getIntValue());

            check ((int) frets.size() == (int) lick.notes.size(),
                   juce::String ("lick ") + lick.id + " tab has one fret per note ("
                       + juce::String ((int) frets.size()) + " frets, "
                       + juce::String ((int) lick.notes.size()) + " notes)");

            if ((int) frets.size() == (int) lick.notes.size())
                for (size_t i = 0; i < frets.size(); ++i)
                    check (openMidi + frets[i] == lick.notes[i],
                           juce::String ("lick ") + lick.id + " tab fret "
                               + juce::String ((int) i) + " is the note the app plays");
        }
    }

    // Every topic has 3..5 exercises, all played (no quizzes in this module), and
    // the first exercise of each topic obliges the topic's lick.
    check (m11->exercises.size() >= 30, "module 11 lists a full exercise set");
    for (const auto& topic : m11->lessons)
    {
        int count = 0;
        bool obligesLick = false;
        for (const auto& e : m11->exercises)
            if (e.lessonId == topic.id)
            {
                ++count;
                if (e.lickId == juce::String ("LK-11.") + topic.id)
                    obligesLick = true;
            }
        check (count >= 3, juce::String ("topic ") + topic.id + " has at least three exercises");
        check (count <= 5, juce::String ("topic ") + topic.id + " has at most five exercises");
        check (obligesLick,
               juce::String ("topic ") + topic.id + " obliges its lick in an exercise");
    }

    // No quizzes: the client asked that module 11's exercises be played on the
    // instrument. Every exercise must be playable (targets, chord spec, chord
    // progression or improvisation context) and every one is tied to a topic.
    for (const auto& e : m11->exercises)
    {
        check (e.lessonId.isNotEmpty(), "exercise " + e.id + " is tied to a topic");
        check (! e.isQuiz(), "exercise " + e.id + " is not a quiz (module 11 is played)");
        const bool playable = ! e.targets.empty() || ! e.chordPitchClasses.empty()
                                || ! e.chordProgression.empty() || e.isImprovisation();
        check (playable, "exercise " + e.id + " is playable/verifiable by the app");
        if (! e.isGate)
            check (e.id.startsWith ("EX-11."), "exercise " + e.id + " follows EX-11.<topico>.<n>");
    }

    // The first exercise of each topic plays the lick: its targets are exactly the
    // lick notes, so the app obliges the phrase.
    for (const auto& topic : m11->lessons)
    {
        const Exercise* lickExercise = nullptr;
        for (const auto& e : m11->exercises)
            if (e.lessonId == topic.id && e.lickId == juce::String ("LK-11.") + topic.id)
            {
                lickExercise = &e;
                break;
            }
        if (lickExercise == nullptr)
            continue;

        const Lick* lk = nullptr;
        for (const auto& l : m11->licks)
            if (l.id == lickExercise->lickId)
                lk = &l;
        check (lk != nullptr, juce::String ("the lick exercise of topic ") + topic.id + " finds its lick");
        if (lk != nullptr)
        {
            std::vector<int> targetMidi;
            for (const auto& t : lickExercise->targets)
                targetMidi.push_back (t.midi);
            check (targetMidi == lk->notes,
                   juce::String ("the lick exercise of topic ") + topic.id
                       + " obliges exactly the lick notes");
        }
    }

    // The topic J lick is the module's rest/tension phrase: its text promises the
    // sixth as the colour tension, so the phrase must actually sound it. Without
    // the sixth the lesson names a sound the student never hears.
    {
        const Lick* jLick = nullptr;
        for (const auto& l : m11->licks)
            if (l.id == "LK-11.J")
                jLick = &l;
        check (jLick != nullptr, "module 11 has the topic J lick");
        if (jLick != nullptr)
        {
            // A minor: A=9. The sixth above the root is F (pitch class 5).
            const bool soundsSixth = std::any_of (jLick->notes.begin(), jLick->notes.end(),
                                                  [] (int midi) { return midi % 12 == 5; });
            check (soundsSixth, "the topic J lick sounds the sixth it announces as tension");
        }
    }

    // --- Improvisation programme (docs/MUSIC.md, Etapa 11) ----------------
    //
    // Central rule: no exercise runs on a bare scale. Every exercise declares the
    // bed it plays over, the cadence the topic teaches and its harmonic level.
    {
        int declared = 0;
        for (const auto& e : m11->exercises)
        {
            check (e.bedModelId.isNotEmpty(),
                   "exercise " + e.id + " declares its backing model (no bare scale)");
            check (course::harmony::findModel (e.bedModelId) != nullptr,
                   "exercise " + e.id + " declares a catalogued backing model ("
                       + e.bedModelId + ")");
            check (course::harmony::findCadence (e.cadenceId) != nullptr,
                   "exercise " + e.id + " declares a catalogued cadence (" + e.cadenceId + ")");
            check (e.harmonicLevel >= 1 && e.harmonicLevel <= 7,
                   "exercise " + e.id + " declares a harmonic level P1..P7");
            check (! e.harmony.empty(),
                   "exercise " + e.id + " carries the form it is judged against");

            if (e.bedModelId.isNotEmpty() && e.harmonicLevel >= 1)
                ++declared;

            // The bed the student hears *is* the declared model: same chords, in
            // the same order. A bed that drifts from the declaration would grade
            // the student against harmony that is not playing.
            const auto bed = course::backingArrangementFor (*m11, e);
            const auto* model = course::harmony::findModel (e.bedModelId);
            if (model != nullptr)
            {
                bool same = bed.chords.size() == model->chords.size();
                if (same)
                    for (std::size_t i = 0; i < model->chords.size(); ++i)
                    {
                        auto played = bed.chords[i].pitchClasses;
                        auto declaredChord = model->chords[i].pitchClasses;
                        std::sort (played.begin(), played.end());
                        std::sort (declaredChord.begin(), declaredChord.end());
                        if (played != declaredChord)
                            same = false;
                    }
                check (same, "exercise " + e.id + " plays exactly the bed it declares ("
                                 + e.bedModelId + ")");
            }

            // The form the app grades against is the same model, chord by chord.
            if (model != nullptr)
            {
                bool sameForm = e.harmony.size() == model->chords.size();
                if (sameForm)
                    for (std::size_t i = 0; i < model->chords.size(); ++i)
                        if (e.harmony[i].context.chordPitchClasses
                                != model->chords[i].pitchClasses)
                            sameForm = false;
                check (sameForm, "exercise " + e.id + " grades against the declared form ("
                                     + e.bedModelId + ")");
            }
        }
        check (declared == (int) m11->exercises.size(),
               "every module 11 exercise declares bed, cadence and level");
    }

    // Harmonic levels progress P1 -> P2 -> P3 inside each topic (doc §4, Etapa
    // 11: "Progressão harmônica da etapa: P1 → P2 → P3"), so the third exercise
    // is never easier than the first.
    for (const auto& topic : m11->lessons)
    {
        std::vector<int> levels;
        for (const auto& e : m11->exercises)
            if (e.lessonId == topic.id && ! e.isGate)
                levels.push_back (e.harmonicLevel);

        check (levels.size() == 3, juce::String ("topic ") + topic.id + " has three exercises");
        if (levels.size() == 3)
        {
            check (levels[0] == 1 && levels[1] == 2 && levels[2] == 3,
                   juce::String ("topic ") + topic.id + " walks P1 -> P2 -> P3");
        }
    }

    // The (bed, cadence) pairs follow the Etapa 11 table of the programme. The
    // cells list alternatives ("H4/H5, C15/C16"); an empty cadence list means the
    // table prescribes only the bed for that exercise.
    {
        struct Cell { const char* topic; const char* bed; const char* cadence; };
        const std::vector<Cell> cells {
            { "A", "H1", "C02" }, { "A", "H5", "C16" }, { "A", "H7", "C18" },
            { "B", "H1", "C02" }, { "B", "H4", "C15" }, { "B", "H6", "C13" },
            { "C", "H1", "C02" }, { "C", "H5", "C16" }, { "C", "H13", "C10" },
            { "D", "H1", "C02" }, { "D", "H5", "C16" }, { "D", "H12", "C10" },
            { "E", "H1", "" },    { "E", "H4", "" },    { "E", "H17", "" },
            { "F", "H2", "" },    { "F", "H4", "" },    { "F", "H6", "" },
            { "G", "H2", "C01" }, { "G", "H6", "C05" }, { "G", "H10", "C24" },
            { "H", "H1", "C17" }, { "H", "H9", "C23" }, { "H", "H19", "C27" },
            { "I", "H1", "C06" }, { "I", "H9", "C23" }, { "I", "H16", "C27" },
            { "J", "H2", "" },    { "J", "H5", "" },    { "J", "H8", "C22" },
        };

        for (const auto& cell : cells)
        {
            const Exercise* chosen = nullptr;
            for (const auto& e : m11->exercises)
                if (e.lessonId == cell.topic && e.bedModelId == cell.bed)
                    chosen = &e;

            check (chosen != nullptr,
                   juce::String ("topic ") + cell.topic + " uses the bed " + cell.bed
                       + " the programme prescribes");

            if (chosen != nullptr && juce::String (cell.cadence).isNotEmpty())
                check (chosen->cadenceId == cell.cadence,
                       juce::String ("topic ") + cell.topic + " exercise over " + cell.bed
                           + " cites the cadence " + cell.cadence);
        }
    }

    // The expected notes of a played exercise have to fit the harmony under them:
    // a lick that names notes outside every chord scale of the bed teaches a
    // phrase the student cannot use there.
    for (const auto& e : m11->exercises)
    {
        if (e.targets.empty())
            continue;

        std::vector<int> allowed;
        for (const auto& segment : e.harmony)
            for (int pc : segment.context.scalePitchClasses)
                allowed.push_back (pc);

        bool fits = true;
        for (const auto& target : e.targets)
            if (std::find (allowed.begin(), allowed.end(), target.midi % 12) == allowed.end())
                fits = false;

        check (fits, "exercise " + e.id + " plays only notes the bed's harmony accepts");
    }

    // Improvisation exercises (REQ-011/REQ-012) are graded by note role against
    // the form and are not gated by the grid.
    int improvCount = 0;
    for (const auto& e : m11->exercises)
        if (e.isImprovisation())
        {
            ++improvCount;
            check (! e.restNotes.chordPitchClasses.empty(),
                   "improvisation exercise " + e.id + " defines the opening context");
            check (! e.usesGrid, "improvisation exercise " + e.id + " is not grid-gated");
        }
    check (improvCount >= 10, "every topic ends with an improvisation over its form");

    // The pentatonic topics keep the apostila's definition: both pentatonics are
    // FIVE-note scales, and the topic's lick is where that sounds (the exercises
    // now carry them over a bed instead of a bare scale).
    for (const auto& lick : m11->licks)
    {
        auto pitchClasses = [&lick]
        {
            std::vector<int> out;
            for (int midi : lick.notes)
                out.push_back (midi % 12);
            std::sort (out.begin(), out.end());
            out.erase (std::unique (out.begin(), out.end()), out.end());
            return out;
        }();

        if (lick.id == "LK-11.C")
            check (pitchClasses == std::vector<int> { 0, 2, 4, 7, 9 },
                   "pentatônica menor 7 is the five-note scale A C D E G (apostila)");
        if (lick.id == "LK-11.D")
            check (pitchClasses == std::vector<int> { 0, 2, 4, 6, 9 },
                   "pentatônica menor 6 is the five-note scale A C D E F# (apostila)");
    }

    // The pentatonic topics end on the blues (doc, Etapa 11 row 2): the menor 7
    // over the minor blues, the menor 6 over the major blues.
    for (const auto& e : m11->exercises)
    {
        if (e.id == "EX-11.C.3")
        {
            check (e.bedModelId == "H13", "EX-11.C.3 (menor 7) runs over the minor blues");
            check (e.harmony.size() == 12, "EX-11.C.3 keeps the twelve-bar form");
            check (e.harmony.front().context.chordPitchClasses
                       == std::vector<int> { 0, 4, 7, 9 },
                   "EX-11.C.3 opens on Am7 (A C E G)");
        }
        if (e.id == "EX-11.D.3")
        {
            check (e.bedModelId == "H12", "EX-11.D.3 (menor 6) runs over the major blues");
            check (e.harmony.size() == 12, "EX-11.D.3 keeps the twelve-bar form");
            check (e.harmony.front().context.chordPitchClasses
                       == std::vector<int> { 1, 4, 7, 9 },
                   "EX-11.D.3 opens on A7 (A C# E G)");
        }
    }

    // Explanation: >=5 pages per topic, at least one table and one image, and the
    // media the client asked for (images, audio, scores with audio).
    auto detailChars = [] (const LessonBlock& topic)
    {
        int total = 0;
        for (const auto& item : topic.detail)
        {
            total += item.text.length();
            for (const auto& cell : item.columns)
                total += cell.length();
            for (const auto& row : item.rows)
                for (const auto& cell : row)
                    total += cell.length();
        }
        return total;
    };

    bool anyAudio = false;
    bool anyScore = false;
    for (const auto& topic : m11->lessons)
    {
        const int chars = detailChars (topic);
        check (chars >= content::minTopicChars,
               juce::String ("topic ") + topic.id + " has at least "
                   + juce::String (content::minPages) + " pages (" + juce::String (chars) + " chars)");

        int images = 0, tables = 0, audios = 0, scores = 0;
        for (const auto& item : topic.detail)
        {
            if (item.kind == ContentKind::image) ++images;
            else if (item.kind == ContentKind::table) ++tables;
            else if (item.kind == ContentKind::audio) ++audios;
            else if (item.kind == ContentKind::score) ++scores;
        }
        check (images >= 1, juce::String ("topic ") + topic.id + " has at least one image");
        check (tables >= 1, juce::String ("topic ") + topic.id + " has at least one table");
        check (audios >= 1, juce::String ("topic ") + topic.id + " demonstrates with audio (REQ-004)");
        check (scores >= 1, juce::String ("topic ") + topic.id + " has a score with its audio (REQ-004)");
        anyAudio = anyAudio || audios > 0;
        anyScore = anyScore || scores > 0;
    }
    check (anyAudio, "module 11 demonstrates every example with audio (REQ-004)");
    check (anyScore, "module 11 has scores with their audio (REQ-004)");

    // Every diagram and score named by the content is embedded in the binary, and
    // every score plays exactly what its image draws.
    for (const auto& topic : m11->lessons)
        for (const auto& item : topic.detail)
        {
            if (item.kind == ContentKind::image || item.kind == ContentKind::score)
                check (content::diagramExists (item.imageName),
                       juce::String ("topic ") + topic.id + " references the image '"
                           + item.imageName + "'");
            if (item.kind == ContentKind::audio || item.kind == ContentKind::score)
            {
                check (! item.notes.empty(),
                       juce::String ("topic ") + topic.id + " has a playable example");
                for (const int midi : item.notes)
                    check (midi >= 0 && midi <= 127,
                           juce::String ("topic ") + topic.id + " example uses a valid MIDI note");
            }
            if (item.kind == ContentKind::score)
            {
                const content::scoreNotes::Entry* drawn = nullptr;
                for (const auto& e : content::scoreNotes::all())
                    if (item.imageName == e.stem)
                        drawn = &e;
                check (drawn != nullptr,
                       juce::String ("score '") + item.imageName + "' has a recorded score image");
                if (drawn != nullptr)
                    check (drawn->notes == item.notes,
                           juce::String ("score '") + item.imageName
                               + "' plays exactly the notes its image draws");
            }
        }

    // The module cites >=1 pattern and >=1 guitarist (REQ-007, REQ-010) and its
    // curated apostilas (REQ-006).
    check (m11->practice.patternId.isNotEmpty(), "module 11 cites a pattern");
    check (! m11->practice.guitarists.isEmpty(), "module 11 cites at least one guitarist");
    check (! m11->sources.isEmpty(), "module 11 cites its curated apostilas (REQ-006)");

    // The gate closes the module: the topic J lick on the grid at the target BPM
    // (REQ-009 accuracy + REQ-015 grid).
    bool hasGate = false;
    for (const auto& e : m11->exercises)
        if (e.isGate)
        {
            hasGate = true;
            check (e.lickId == "LK-11.J", "module 11 gate plays the topic J lick");
            check (e.usesGrid, "module 11 gate is graded against the grid");
            check (! e.targets.empty(), "module 11 gate has playable targets");
        }
    check (hasGate, "module 11 has a gate exercise");

    // Listening references (client request, 2026-11-18, Decision A). The licks
    // are original phrases, so the reference is representative listening — the
    // same vocabulary, never the same phrase. The song/album/year are verified
    // facts; what is still missing is the excerpt (time range), flagged so the UI
    // never presents the reference as the lick's source (AGENTS.md §10).
    for (const auto& lick : m11->licks)
    {
        check (lick.referenceSong.isNotEmpty(),
               juce::String ("lick ") + lick.id + " names a listening reference");
        check (lick.referenceNote.isNotEmpty(),
               juce::String ("lick ") + lick.id + " says what to listen for");
        check (lick.referenceSong.contains ("(") && lick.referenceSong.contains (")"),
               juce::String ("lick ") + lick.id
                   + " names the album/year of the reference (verified fact)");
        check (lick.referenceExcerptPending,
               juce::String ("lick ") + lick.id
                   + " is flagged while the exact excerpt is not mapped yet");
        check (lick.referenceNote.containsIgnoreCase ("mesmo vocabul")
                   || lick.referenceNote.containsIgnoreCase ("mesmo desenho"),
               juce::String ("lick ") + lick.id
                   + " states it is the same vocabulary, not the same phrase");
    }

    // The backing track must play the harmony the exercise runs over (client
    // request, 2026-11-18). A progression exercise keeps its own chords; an
    // improvisation exercise plays its chord in force; a drill falls back to the
    // module's gate vamp.
    for (const auto& e : m11->exercises)
    {
        const auto progression = course::backingProgressionFor (*m11, e);
        check (! progression.empty(), juce::String ("exercise ") + e.id + " has a backing progression");

        if (! e.chordProgression.empty())
        {
            check (progression.size() == e.chordProgression.size(),
                   juce::String ("exercise ") + e.id + " backing follows its own chord count");
            for (size_t i = 0; i < e.chordProgression.size(); ++i)
            {
                std::vector<int> normalised;
                for (int pc : e.chordProgression[i])
                    normalised.push_back (((pc % 12) + 12) % 12);
                check (progression[i].pitchClasses == normalised,
                       juce::String ("exercise ") + e.id + " backing chord "
                           + juce::String ((int) i) + " matches the exercise chord");
            }
        }
        else if (! e.harmony.empty())
        {
            // A declared form (improvisation programme): the bed plays the form,
            // chord by chord, and the first chord is the opening context.
            check (progression.size() == e.harmony.size(),
                   juce::String ("exercise ") + e.id + " plays the whole declared form");
            for (std::size_t i = 0; i < progression.size() && i < e.harmony.size(); ++i)
                check (progression[i].pitchClasses == e.harmony[i].context.chordPitchClasses,
                       juce::String ("exercise ") + e.id + " backing chord "
                           + juce::String ((int) i) + " is the declared form's chord");
        }
        else if (! e.restNotes.chordPitchClasses.empty())
        {
            check (progression.size() == 1,
                   juce::String ("exercise ") + e.id + " improvisation plays one chord");
            std::vector<int> normalised;
            for (int pc : e.restNotes.chordPitchClasses)
                normalised.push_back (((pc % 12) + 12) % 12);
            check (progression.front().pitchClasses == normalised,
                   juce::String ("exercise ") + e.id + " backing plays the chord in force");
        }

        for (const auto& chord : progression)
        {
            check (! chord.pitchClasses.empty(),
                   juce::String ("exercise ") + e.id + " backing chord has notes");
            for (int pc : chord.pitchClasses)
                check (pc >= 0 && pc < 12,
                       juce::String ("exercise ") + e.id + " backing pitch class is normalised");
            check (chord.bassMidi >= 33 && chord.bassMidi <= 48,
                   juce::String ("exercise ") + e.id + " bass sits below the pad");
            if (! chord.pitchClasses.empty())
                check ((((chord.bassMidi % 12) + 12) % 12) == chord.pitchClasses.front(),
                       juce::String ("exercise ") + e.id + " bass plays a chord tone");
        }
    }

    // A drill declares no harmony of its own, so the bed falls back to the
    // module's harmonic centre. Module 11's gate is a lick on the grid, so it
    // declares no vamp either: the bed must be A minor, the centre the licks
    // live in — never silence.
    const Exercise* drill = nullptr;
    for (const auto& e : m11->exercises)
        if (e.chordProgression.empty() && e.restNotes.chordPitchClasses.empty()
            && ! e.isGate && ! e.targets.empty())
        {
            drill = &e;
            break;
        }
    check (drill != nullptr, "module 11 has a drill with no harmony of its own");

    if (drill != nullptr)
    {
        // A drill always gets a bed: its topic's own chord example when there is
        // one, otherwise the gate, otherwise A minor (never silence).
        const auto fallback = course::backingProgressionFor (*m11, *drill);
        check (! fallback.empty(), "a drill always gets a bed to play over");
        for (const auto& chord : fallback)
            check (! chord.pitchClasses.empty(), "every fallback chord has notes");
    }


    // The gate-declares-a-vamp branch: a drill then plays the gate's own chords,
    // not the fallback. Built here so the branch cannot regress silently.
    CourseModule gated;
    gated.number = 98;
    Exercise gatedGate;
    gatedGate.id = "GATE-98";
    gatedGate.isGate = true;
    gatedGate.chordProgression = { { 9, 0, 4, 7 }, { 2, 5, 9, 0 } };
    Exercise gatedDrill;
    gatedDrill.id = "EX-98.A.1";
    gatedDrill.targets = { { 60, "C4" } };
    gated.exercises = { gatedGate, gatedDrill };

    const auto fromGate = course::backingProgressionFor (gated, gated.exercises.back());
    check (fromGate.size() == gatedGate.chordProgression.size(),
           "a drill's bed follows the gate vamp when the gate declares one");
    if (fromGate.size() == gatedGate.chordProgression.size())
        for (size_t i = 0; i < fromGate.size(); ++i)
        {
            std::vector<int> expected;
            for (int pc : gatedGate.chordProgression[i])
                expected.push_back (((pc % 12) + 12) % 12);
            check (fromGate[i].pitchClasses == expected,
                   juce::String ("drill bed chord ") + juce::String ((int) i) + " is the gate chord");
        }

    // A module with neither a gate vamp nor a gate chord still gets a bed: A
    // minor, the centre of the module 11 licks.
    CourseModule gateless;
    gateless.number = 99;
    Exercise bare;
    bare.id = "EX-99.A.1";
    bare.targets = { { 60, "C4" }, { 62, "D4" } };
    gateless.exercises.push_back (bare);

    const auto lastResort = course::backingProgressionFor (gateless, gateless.exercises.front());
    check (lastResort.size() == 1, "a module without a gate still gets a one-chord bed");
    check (lastResort.front().pitchClasses == std::vector<int> { 9, 0, 4 },
           "the last-resort bed is A minor");
}

// Provenance of every lick (client request, 2026-11-17): the UI shows where the
// phrase comes from. The 28 course licks are original phrases (docs/LICKS.md §7),
// so the type must say so; the apostila and the topic give the student the
// context of study, and the page only exists when a lick was transcribed.
void testLickProvenance()
{
    using namespace cursomusica;

    for (int number : { 11, 12, 13 })
    {
        const auto* module = ModuleCatalog::findModule (number);
        check (module != nullptr, "module " + juce::String (number) + " exists");
        if (module == nullptr)
            continue;

        for (const auto& lick : module->licks)
        {
            const auto where = "lick " + lick.id;
            check (lick.sourceType == LickSourceType::fictional,
                   where + " is classified as an original phrase of the course");
            check (lick.sourceTitle.isNotEmpty(), where + " names the backing apostila");
            check (lick.sourceTitle != lick.source,
                   where + " shows the apostila title, not the file stem");
            check (lick.sourcePage == 0,
                   where + " has no page while it is not a transcription");
            check (lick.subject.isNotEmpty(), where + " names the topic it teaches");

            const auto suffix = lick.id.fromFirstOccurrenceOf (".", false, false);
            juce::String topicTitle;
            for (const auto& lesson : module->lessons)
                if (lesson.id == suffix)
                    topicTitle = lesson.title;
            check (lick.subject == topicTitle, where + " subject matches its topic title");
        }
    }

    check (lickSourceTypeLabel (LickSourceType::fictional).containsIgnoreCase ("original"),
           "the fictional label says the phrase is original");
    check (lickSourceTypeLabel (LickSourceType::apostila) == "apostila",
           "the apostila label names the apostila");
    check (lickSourceTypeLabel (LickSourceType::guitarist).containsIgnoreCase ("guitarrista"),
           "the guitarist label names the reference player");
}

// Module 12 — arpejos, vocabulário e cultura de frases (Etapa 12). Mirrors
// testModule11: the module must teach, declare the harmonic programme and be
// verifiable, not just list exercises.
void testModule13()
{
    std::cout << "Module13\n";
    using namespace cursomusica;

    const auto* m13 = ModuleCatalog::findModule (13);
    check (m13 != nullptr, "module 13 exists");
    if (m13 == nullptr)
        return;

    check (m13->implemented, "module 13 is implemented");
    check (m13->number == 13, "module 13 has number 13");
    check (m13->usesTempo, "module 13 uses a BPM target");
    check (m13->targetBpm == 108, "module 13 target BPM is 108 (MUSIC.md)");
    check (m13->level == 5, "module 13 is level 5 (MUSIC.md)");
    check (m13->onGridTarget > 0.81f && m13->onGridTarget < 0.83f,
           "module 13 on_grid_ratio target is 0.82 (MUSIC.md)");
    check (m13->objective.containsIgnoreCase ("sonoridade")
               || m13->objective.containsIgnoreCase ("inten"),
           "module 13 objective is about choosing sonorities for the same harmony");
    check (m13->lessons.size() == 8, "module 13 has eight topics (A..H)");
    check (m13->lessons.front().id == "A" && m13->lessons.back().id == "H",
           "module 13 topics run A..H in order");

    // The eleven contents of Etapa 13 (13.1..13.11) must all be covered by the
    // eight topics: menor + híbrida, blues, mistura maior/menor, harmônica e
    // melódica, espanhola, cromatismo, diminuta/simétrica e a síntese.
    {
        struct Expected { const char* topic; const char* keyword; };
        const std::vector<Expected> expected {
            { "A", "menor" },   { "B", "blues" },   { "C", "mistura" },
            { "D", "harmônic" }, { "E", "espanhol" }, { "F", "cromát" },
            { "G", "diminuta" }, { "H", "inten" },
        };
        for (const auto& item : expected)
        {
            const LessonBlock* block = nullptr;
            for (const auto& lesson : m13->lessons)
                if (lesson.id == item.topic)
                    block = &lesson;
            check (block != nullptr, juce::String ("module 13 has topic ") + item.topic);
            if (block != nullptr)
                check (block->title.containsIgnoreCase (item.keyword),
                       juce::String ("topic ") + item.topic + " covers '" + item.keyword + "'");
        }
    }

    // One lick per topic (module 11 rule, kept): notes, guitarist, pattern, tab.
    check (m13->licks.size() == 8, "module 13 has one lick per topic");
    for (const auto& topic : m13->lessons)
    {
        const Lick* found = nullptr;
        for (const auto& l : m13->licks)
            if (l.id == juce::String ("LK-13.") + topic.id)
                found = &l;
        check (found != nullptr, juce::String ("topic ") + topic.id + " has a lick");
        if (found == nullptr)
            continue;

        check (! found->notes.empty(), juce::String ("lick ") + found->id + " carries notes to play");
        check (found->guitarist.isNotEmpty(), juce::String ("lick ") + found->id + " cites a guitarist (REQ-007)");
        check (found->patternId.isNotEmpty(), juce::String ("lick ") + found->id + " cites a pattern (REQ-010)");
        check (found->source.isNotEmpty(), juce::String ("lick ") + found->id + " cites a curated apostila (REQ-006)");
        check (course::patternSignatureHolds (found->patternId, found->notes),
               juce::String ("lick ") + found->id + " plays the pattern it cites (" + found->patternId + ")");

        check (found->referenceSong.isNotEmpty(), juce::String ("lick ") + found->id + " names a listening reference");
        check (found->referenceSong.contains ("(") && found->referenceSong.contains (")"),
               juce::String ("lick ") + found->id + " names the album/year of the reference");
        check (found->referenceNote.containsIgnoreCase ("mesmo vocabul")
                   || found->referenceNote.containsIgnoreCase ("mesmo desenho"),
               juce::String ("lick ") + found->id + " states it is the same vocabulary, not the same phrase");
        check (found->referenceExcerptPending,
               juce::String ("lick ") + found->id + " is flagged while the excerpt is unmapped");
    }

    // Every pattern a lick cites is defined by the course (docs/MUSIC.md §1).
    {
        const juce::StringArray catalogue { "PTN-M-3", "PTN-M-4", "PTN-M-SCALE",
                                            "PTN-M-3rds", "PTN-M-4ths", "PTN-M-TRIQ",
                                            "PTN-M-P31", "PTN-M-SKIP", "PTN-M-REST",
                                            "PTN-A-TRIAD", "PTN-A-DROP2", "PTN-A-DROP3" };
        for (const auto& lick : m13->licks)
            check (catalogue.contains (lick.patternId),
                   juce::String ("lick ") + lick.id + " cites a catalogued pattern id");
    }

    // The tab is the written reading of the phrase: every fret on the named
    // string must be exactly the note the app plays and expects.
    {
        const auto openStringMidi = [] (juce::juce_wchar name) -> int
        {
            switch (name)
            {
                case 'e': return 64;
                case 'B': return 59;
                case 'G': return 55;
                case 'D': return 50;
                case 'A': return 45;
                case 'E': return 40;
                default:  return -1;
            }
        };

        for (const auto& lick : m13->licks)
        {
            const auto tab = lick.tab.trim();
            check (tab.length() > 4 && tab[1] == '|',
                   juce::String ("lick ") + lick.id + " writes a single-string tab");
            if (tab.length() <= 4 || tab[1] != '|')
                continue;

            const int openMidi = openStringMidi (tab[0]);
            check (openMidi > 0, juce::String ("lick ") + lick.id + " names a real string");

            std::vector<int> frets;
            for (const auto& token : juce::StringArray::fromTokens (
                     tab.fromFirstOccurrenceOf ("|", false, false).replace ("|", "-"), "-", ""))
                if (token.isNotEmpty())
                    frets.push_back (token.getIntValue());

            check ((int) frets.size() == (int) lick.notes.size(),
                   juce::String ("lick ") + lick.id + " tab has one fret per note");
            if ((int) frets.size() == (int) lick.notes.size())
                for (size_t i = 0; i < frets.size(); ++i)
                    check (openMidi + frets[i] == lick.notes[i],
                           juce::String ("lick ") + lick.id + " tab fret "
                               + juce::String ((int) i) + " is the note the app plays");
        }
    }

    // Every topic has three exercises (P1 -> P3 -> P4+), all played, and the
    // first one obliges the topic's lick.
    check (m13->exercises.size() >= 24, "module 13 lists a full exercise set");
    for (const auto& topic : m13->lessons)
    {
        int count = 0;
        bool obligesLick = false;
        for (const auto& e : m13->exercises)
            if (e.lessonId == topic.id)
            {
                ++count;
                if (e.lickId == juce::String ("LK-13.") + topic.id)
                    obligesLick = true;
            }
        check (count >= 3, juce::String ("topic ") + topic.id + " has at least three exercises");
        check (count <= 5, juce::String ("topic ") + topic.id + " has at most five exercises");
        check (obligesLick, juce::String ("topic ") + topic.id + " obliges its lick in an exercise");
    }

    for (const auto& e : m13->exercises)
    {
        check (e.lessonId.isNotEmpty(), "exercise " + e.id + " is tied to a topic");
        check (! e.isQuiz(), "exercise " + e.id + " is not a quiz (module 13 is played)");
        const bool playable = ! e.targets.empty() || ! e.chordPitchClasses.empty()
                                || ! e.chordProgression.empty() || e.isImprovisation();
        check (playable, "exercise " + e.id + " is playable/verifiable by the app");
        if (! e.isGate)
            check (e.id.startsWith ("EX-13."), "exercise " + e.id + " follows EX-13.<topico>.<n>");
    }

    // The lick exercise plays exactly the lick notes.
    for (const auto& topic : m13->lessons)
    {
        const Exercise* lickExercise = nullptr;
        for (const auto& e : m13->exercises)
            if (e.lessonId == topic.id && e.lickId == juce::String ("LK-13.") + topic.id)
                lickExercise = &e;
        if (lickExercise == nullptr)
            continue;

        const Lick* lk = nullptr;
        for (const auto& l : m13->licks)
            if (l.id == lickExercise->lickId)
                lk = &l;
        check (lk != nullptr, juce::String ("the lick exercise of topic ") + topic.id + " finds its lick");
        if (lk != nullptr)
        {
            std::vector<int> targetMidi;
            for (const auto& t : lickExercise->targets)
                targetMidi.push_back (t.midi);
            check (targetMidi == lk->notes,
                   juce::String ("the lick exercise of topic ") + topic.id
                       + " obliges exactly the lick notes");
        }
    }

    // --- Improvisation programme (docs/MUSIC.md, Etapa 13) ----------------
    for (const auto& e : m13->exercises)
    {
        check (e.bedModelId.isNotEmpty(),
               "exercise " + e.id + " declares its backing model (no bare scale)");
        const auto* model = course::harmony::findModel (e.bedModelId);
        check (model != nullptr,
               "exercise " + e.id + " declares a catalogued backing model (" + e.bedModelId + ")");
        const auto* cadence = course::harmony::findCadence (e.cadenceId);
        check (cadence != nullptr,
               "exercise " + e.id + " declares a catalogued cadence (" + e.cadenceId + ")");
        check (e.harmonicLevel >= 1 && e.harmonicLevel <= 7,
               "exercise " + e.id + " declares a harmonic level P1..P7");
        check (! e.harmony.empty(), "exercise " + e.id + " carries the form it is judged against");

        if (model != nullptr && cadence != nullptr)
        {
            const auto compatible = course::harmony::compatibleCadences (e.bedModelId);
            check (std::find (compatible.begin(), compatible.end(), e.cadenceId) != compatible.end(),
                   "exercise " + e.id + " cites a cadence its bed can deliver ("
                       + e.bedModelId + " / " + e.cadenceId + ")");
        }

        const auto bed = course::backingArrangementFor (*m13, e);
        if (model != nullptr)
        {
            bool same = bed.chords.size() == model->chords.size();
            if (same)
                for (std::size_t i = 0; i < model->chords.size(); ++i)
                {
                    auto played = bed.chords[i].pitchClasses;
                    auto declaredChord = model->chords[i].pitchClasses;
                    std::sort (played.begin(), played.end());
                    std::sort (declaredChord.begin(), declaredChord.end());
                    if (played != declaredChord)
                        same = false;
                }
            check (same, "exercise " + e.id + " plays exactly the bed it declares (" + e.bedModelId + ")");

            bool sameForm = e.harmony.size() == model->chords.size();
            if (sameForm)
                for (std::size_t i = 0; i < model->chords.size(); ++i)
                    if (e.harmony[i].context.chordPitchClasses != model->chords[i].pitchClasses)
                        sameForm = false;
            check (sameForm, "exercise " + e.id + " grades against the declared form (" + e.bedModelId + ")");
        }
    }

    // The (bed, cadence) pairs follow the Etapa 13 table of the programme.
    {
        struct Cell { const char* topic; const char* bed; const char* cadence; };
        const std::vector<Cell> cells {
            { "A", "H1", "C02" },  { "A", "H7", "C16" },  { "A", "H19", "C17" },
            { "B", "H12", "C09" }, { "B", "H13", "C10" }, { "B", "H14", "C29" },
            { "C", "H3", "C01" },  { "C", "H6", "C16" },  { "C", "H17", "C21" },
            { "D", "H9", "C23" },  { "D", "H16", "C27" },
            { "E", "H19", "C17" }, { "E", "H19", "C16" }, { "E", "H19", "C21" },
            { "F", "H1", "C02" },  { "F", "H8", "C22" },  { "F", "H16", "C27" },
            { "G", "H3", "C02" },  { "G", "H11", "C30" }, { "G", "H16", "C27" },
            { "H", "H1", "C02" },  { "H", "H5", "C16" },  { "H", "H16", "C27" },
        };

        for (const auto& cell : cells)
        {
            // A topic may keep the same bed in more than one exercise (the Spanish
            // topics do), so the pair is looked up, not "the last exercise".
            const Exercise* chosen = nullptr;
            for (const auto& e : m13->exercises)
                if (e.lessonId == cell.topic && e.bedModelId == cell.bed
                    && e.cadenceId == cell.cadence && ! e.isGate)
                    chosen = &e;

            check (chosen != nullptr,
                   juce::String ("topic ") + cell.topic + " has an exercise over " + cell.bed
                       + " citing the cadence " + cell.cadence
                       + " the Etapa 13 table prescribes");
        }
    }

    // The harmonic level is the difficulty of the form, so it is a function of
    // the bed: one chord is P1, two chords P3, a cycle of three to five chords
    // P4, the twelve-bar blues P5, a full form P6 and a modulating form P7. The
    // stage walks P1 -> P3 -> P4/P6 and never ends easier than it starts.
    auto expectedLevel = [] (const course::harmony::BackingModelDef& model)
    {
        const int chords = (int) model.chords.size();
        if (chords <= 1) return 1;
        if (chords == 2) return 3;
        if (chords <= 5) return 4;
        if (chords == 12) return 5;
        return model.code == "H16" ? 7 : 6;
    };

    for (const auto& e : m13->exercises)
        if (const auto* model = course::harmony::findModel (e.bedModelId))
            check (e.harmonicLevel == expectedLevel (*model),
                   "exercise " + e.id + " declares the level its bed has (P"
                       + juce::String (expectedLevel (*model)) + ")");
    for (const auto& topic : m13->lessons)
    {
        std::vector<int> levels;
        for (const auto& e : m13->exercises)
            if (e.lessonId == topic.id && ! e.isGate)
                levels.push_back (e.harmonicLevel);

        check ((int) levels.size() == 3, juce::String ("topic ") + topic.id + " has three exercises");
        if ((int) levels.size() != 3)
            continue;

        check (levels.back() >= levels.front(),
               juce::String ("topic ") + topic.id + " ends at least as hard as it starts");
        check (levels.back() >= 4,
               juce::String ("topic ") + topic.id + " ends on a form (P4 or harder)");
    }

    // The notes an exercise expects must fit the harmony it declares under them.
    for (const auto& e : m13->exercises)
    {
        if (e.targets.empty())
            continue;

        std::vector<int> allowed;
        for (const auto& segment : e.harmony)
            for (int pc : segment.context.scalePitchClasses)
                allowed.push_back (pc);

        bool fits = true;
        for (const auto& target : e.targets)
            if (std::find (allowed.begin(), allowed.end(), target.midi % 12) == allowed.end())
                fits = false;

        check (fits, "exercise " + e.id + " plays only notes the declared harmony accepts");
    }

    // The intention changes with the chord where the topic teaches that: the
    // hybrid (A), the minor cadence (D) and the Spanish topics (E, gate) must
    // carry different scales in their segments, not one scale for the whole form.
    for (const auto& e : m13->exercises)
        if (e.id == "EX-13.A.3" || e.id == "EX-13.D.1" || e.id == "EX-13.E.1" || e.isGate)
        {
            bool differs = false;
            for (std::size_t i = 1; i < e.harmony.size(); ++i)
                if (e.harmony[i].context.scalePitchClasses
                        != e.harmony[0].context.scalePitchClasses)
                    differs = true;
            check (differs, "exercise " + e.id + " changes the scale when the chord changes");
        }

    // The Spanish sonority needs the G# over the dominant and the C natural over
    // the tonic (panel rule: the base must evidence the sonority).
    for (const auto& e : m13->exercises)
        if (e.id == "EX-13.E.1" || e.isGate)
            if (e.harmony.size() == 3)
            {
                const auto& tonic = e.harmony.front().context.scalePitchClasses;
                const auto& dominant = e.harmony.back().context.scalePitchClasses;
                check (std::find (tonic.begin(), tonic.end(), 0) != tonic.end(),
                       "exercise " + e.id + " keeps the C natural of the Phrygian over the tonic");
                check (std::find (dominant.begin(), dominant.end(), 8) != dominant.end(),
                       "exercise " + e.id + " keeps the G# of the harmonic minor over the dominant");
            }

    // Improvisation exercises (REQ-011/REQ-012) are graded by note role against
    // the form and are not gated by the grid.
    int improvCount = 0;
    for (const auto& e : m13->exercises)
        if (e.isImprovisation())
        {
            ++improvCount;
            check (! e.restNotes.chordPitchClasses.empty(),
                   "improvisation exercise " + e.id + " defines the opening context");
            check (! e.usesGrid, "improvisation exercise " + e.id + " is not grid-gated");
        }
    check (improvCount >= 8, "every topic ends with an improvisation over its form");

    // The blues topics declare the blues scale: the app must accept the blue
    // note it teaches (the chord scale alone would reject it).
    for (const auto& e : m13->exercises)
        if (e.id == "EX-13.B.1" || e.id == "EX-13.B.3")
        {
            bool blueNote = false;
            for (const auto& segment : e.harmony)
                if (std::find (segment.context.scalePitchClasses.begin(),
                               segment.context.scalePitchClasses.end(), 3)
                        != segment.context.scalePitchClasses.end())
                    blueNote = true;
            check (blueNote, "exercise " + e.id + " accepts the blue note (Eb) it teaches");
        }

    // Explanation: five to ten pages per topic, image, table, audio and score
    // with audio (client rule, 2026-11-17: the topics must not be thin).
    auto detailChars = [] (const LessonBlock& topic)
    {
        int total = 0;
        for (const auto& item : topic.detail)
        {
            total += item.text.length();
            for (const auto& cell : item.columns)
                total += cell.length();
            for (const auto& row : item.rows)
                for (const auto& cell : row)
                    total += cell.length();
        }
        return total;
    };

    for (const auto& topic : m13->lessons)
    {
        const int chars = detailChars (topic);
        check (chars >= content::minTopicChars,
               juce::String ("topic ") + topic.id + " has at least "
                   + juce::String (content::minPages) + " pages (" + juce::String (chars) + " chars)");
        check (chars <= content::maxTopicChars,
               juce::String ("topic ") + topic.id + " has at most "
                   + juce::String (content::maxPages) + " pages (" + juce::String (chars) + " chars)");

        int images = 0, tables = 0, audios = 0, scores = 0;
        for (const auto& item : topic.detail)
        {
            if (item.kind == ContentKind::image) ++images;
            else if (item.kind == ContentKind::table) ++tables;
            else if (item.kind == ContentKind::audio) ++audios;
            else if (item.kind == ContentKind::score) ++scores;

            if (item.kind == ContentKind::image || item.kind == ContentKind::score)
                check (content::diagramExists (item.imageName),
                       juce::String ("topic ") + topic.id + " references the image '"
                           + item.imageName + "'");
            if (item.kind == ContentKind::audio || item.kind == ContentKind::score)
            {
                check (! item.notes.empty(),
                       juce::String ("topic ") + topic.id + " has a playable example");
                for (const int midi : item.notes)
                    check (midi >= 0 && midi <= 127,
                           juce::String ("topic ") + topic.id + " example uses a valid MIDI note");
            }

            if (item.kind == ContentKind::score)
            {
                const content::scoreNotes::Entry* drawn = nullptr;
                for (const auto& entry : content::scoreNotes::all())
                    if (item.imageName == entry.stem)
                        drawn = &entry;
                check (drawn != nullptr,
                       juce::String ("score '") + item.imageName + "' has a recorded score image");
                if (drawn != nullptr)
                    check (drawn->notes == item.notes,
                           juce::String ("score '") + item.imageName
                               + "' plays exactly the notes its image draws");
            }
        }
        check (images >= 1, juce::String ("topic ") + topic.id + " has at least one image");
        check (tables >= 1, juce::String ("topic ") + topic.id + " has at least one table");
        check (audios >= 1, juce::String ("topic ") + topic.id + " demonstrates with audio (REQ-004)");
        check (scores >= 1, juce::String ("topic ") + topic.id + " has a score with its audio (REQ-004)");
    }

    // Patterns, guitarists and curated apostilas (REQ-006/REQ-007/REQ-010).
    check (m13->practice.patternId.isNotEmpty(), "module 13 cites a pattern");
    check (! m13->practice.patternUse.isEmpty(), "module 13 explains how the pattern is used");
    check (! m13->practice.guitarists.isEmpty(), "module 13 cites at least one guitarist");
    check (! m13->sources.isEmpty(), "module 13 cites its curated apostilas (REQ-006)");

    // The gate closes the module: the Spanish lick on the grid at the target BPM.
    bool hasGate = false;
    for (const auto& e : m13->exercises)
        if (e.isGate)
        {
            hasGate = true;
            check (e.lickId == "LK-13.E", "module 13 gate plays the topic E lick");
            check (e.usesGrid, "module 13 gate is graded against the grid");
            check (! e.targets.empty(), "module 13 gate has playable targets");
            check (e.targetBpm == 108, "module 13 gate runs at the module's target BPM");
            check (e.bedModelId == "H19", "module 13 gate runs over the Spanish progression");
        }
    check (hasGate, "module 13 has a gate exercise");
    check (m13->gateChallenge.containsIgnoreCase ("108"),
           "module 13 gate challenge states the target BPM");
}

void testModule12()
{
    std::cout << "Module12\n";
    using namespace cursomusica;

    const auto* m12 = ModuleCatalog::findModule (12);
    check (m12 != nullptr, "module 12 exists");
    if (m12 == nullptr)
        return;

    check (m12->implemented, "module 12 is implemented");
    check (m12->number == 12, "module 12 has number 12");
    check (m12->usesTempo, "module 12 uses a BPM target");
    check (m12->targetBpm == 104, "module 12 target BPM is 104 (MUSIC.md)");
    check (m12->level == 5, "module 12 is level 5 (MUSIC.md)");
    check (m12->onGridTarget > 0.81f && m12->onGridTarget < 0.83f,
           "module 12 on_grid_ratio target is 0.82 (MUSIC.md)");
    check (m12->objective.containsIgnoreCase ("vocabul")
               || m12->objective.containsIgnoreCase ("frases"),
           "module 12 objective is about building vocabulary, not running scales");
    check (m12->lessons.size() == 10, "module 12 has ten topics (A..J)");
    check (m12->lessons.front().id == "A" && m12->lessons.back().id == "J",
           "module 12 topics run A..J in order");

    // The thirteen contents of Etapa 12 must all be covered by the ten topics:
    // arpejos maiores/menores, tétrades, maneiras de arpejar, desmontagem,
    // frases sobre pentatônicas, frases sobre arpejos, tensão e resolução, dez
    // frases, frases blues, cromatismos, agudo/grave, tocar e cantar, estilos.
    {
        struct Expected { const char* topic; const char* keyword; };
        const std::vector<Expected> expected {
            { "A", "maiores e menores" }, { "B", "trades" }, { "C", "maneiras de arpejar" },
            { "D", "pentat" },      { "E", "frases sobre arpejos" }, { "F", "tens" },
            { "G", "dez frases" },        { "H", "blues" },       { "I", "cantar" },
            { "J", "estilos" },
        };
        for (const auto& item : expected)
        {
            const LessonBlock* block = nullptr;
            for (const auto& lesson : m12->lessons)
                if (lesson.id == item.topic)
                    block = &lesson;
            check (block != nullptr, juce::String ("module 12 has topic ") + item.topic);
            if (block != nullptr)
                check (block->title.containsIgnoreCase (item.keyword),
                       juce::String ("topic ") + item.topic + " covers '" + item.keyword + "'");
        }
    }

    // One lick per topic (module 11 rule, kept): notes, guitarist, pattern, tab.
    check (m12->licks.size() == 10, "module 12 has one lick per topic");
    for (const auto& topic : m12->lessons)
    {
        const Lick* found = nullptr;
        for (const auto& l : m12->licks)
            if (l.id == juce::String ("LK-12.") + topic.id)
                found = &l;
        check (found != nullptr, juce::String ("topic ") + topic.id + " has a lick");
        if (found == nullptr)
            continue;

        check (! found->notes.empty(), juce::String ("lick ") + found->id + " carries notes to play");
        check (found->guitarist.isNotEmpty(), juce::String ("lick ") + found->id + " cites a guitarist (REQ-007)");
        check (found->patternId.isNotEmpty(), juce::String ("lick ") + found->id + " cites a pattern (REQ-010)");
        check (found->source.isNotEmpty(), juce::String ("lick ") + found->id + " cites a curated apostila (REQ-006)");
        check (course::patternSignatureHolds (found->patternId, found->notes),
               juce::String ("lick ") + found->id + " plays the pattern it cites (" + found->patternId + ")");

        // Listening reference (Decision A): the same vocabulary, never the same
        // phrase; the album/year are verified facts, the excerpt is still pending.
        check (found->referenceSong.isNotEmpty(), juce::String ("lick ") + found->id + " names a listening reference");
        check (found->referenceSong.contains ("(") && found->referenceSong.contains (")"),
               juce::String ("lick ") + found->id + " names the album/year of the reference");
        check (found->referenceNote.containsIgnoreCase ("mesmo vocabul")
                   || found->referenceNote.containsIgnoreCase ("mesmo desenho"),
               juce::String ("lick ") + found->id + " states it is the same vocabulary, not the same phrase");
        check (found->referenceExcerptPending,
               juce::String ("lick ") + found->id + " is flagged while the excerpt is unmapped");
    }

    // Every pattern a lick cites is defined by the course (docs/MUSIC.md §1).
    {
        const juce::StringArray catalogue { "PTN-M-3", "PTN-M-4", "PTN-M-SCALE",
                                            "PTN-M-3rds", "PTN-M-4ths", "PTN-M-TRIQ",
                                            "PTN-M-P31", "PTN-M-SKIP", "PTN-M-REST",
                                            "PTN-A-TRIAD", "PTN-A-DROP2", "PTN-A-DROP3" };
        for (const auto& lick : m12->licks)
            check (catalogue.contains (lick.patternId),
                   juce::String ("lick ") + lick.id + " cites a catalogued pattern id");
    }

    // The tab is the written reading of the phrase: every fret on the named
    // string must be exactly the note the app plays and expects.
    {
        const auto openStringMidi = [] (juce::juce_wchar name) -> int
        {
            switch (name)
            {
                case 'e': return 64;
                case 'B': return 59;
                case 'G': return 55;
                case 'D': return 50;
                case 'A': return 45;
                case 'E': return 40;
                default:  return -1;
            }
        };

        for (const auto& lick : m12->licks)
        {
            const auto tab = lick.tab.trim();
            check (tab.length() > 4 && tab[1] == '|',
                   juce::String ("lick ") + lick.id + " writes a single-string tab");
            if (tab.length() <= 4 || tab[1] != '|')
                continue;

            const int openMidi = openStringMidi (tab[0]);
            check (openMidi > 0, juce::String ("lick ") + lick.id + " names a real string");

            std::vector<int> frets;
            for (const auto& token : juce::StringArray::fromTokens (
                     tab.fromFirstOccurrenceOf ("|", false, false).replace ("|", "-"), "-", ""))
                if (token.isNotEmpty())
                    frets.push_back (token.getIntValue());

            check ((int) frets.size() == (int) lick.notes.size(),
                   juce::String ("lick ") + lick.id + " tab has one fret per note");
            if ((int) frets.size() == (int) lick.notes.size())
                for (size_t i = 0; i < frets.size(); ++i)
                    check (openMidi + frets[i] == lick.notes[i],
                           juce::String ("lick ") + lick.id + " tab fret "
                               + juce::String ((int) i) + " is the note the app plays");
        }
    }

    // Every topic has three exercises (P1 -> P2 -> P3+), all played, and the
    // first one obliges the topic's lick.
    check (m12->exercises.size() >= 30, "module 12 lists a full exercise set");
    for (const auto& topic : m12->lessons)
    {
        int count = 0;
        bool obligesLick = false;
        for (const auto& e : m12->exercises)
            if (e.lessonId == topic.id)
            {
                ++count;
                if (e.lickId == juce::String ("LK-12.") + topic.id)
                    obligesLick = true;
            }
        check (count >= 3, juce::String ("topic ") + topic.id + " has at least three exercises");
        check (count <= 5, juce::String ("topic ") + topic.id + " has at most five exercises");
        check (obligesLick, juce::String ("topic ") + topic.id + " obliges its lick in an exercise");
    }

    for (const auto& e : m12->exercises)
    {
        check (e.lessonId.isNotEmpty(), "exercise " + e.id + " is tied to a topic");
        check (! e.isQuiz(), "exercise " + e.id + " is not a quiz (module 12 is played)");
        const bool playable = ! e.targets.empty() || ! e.chordPitchClasses.empty()
                                || ! e.chordProgression.empty() || e.isImprovisation();
        check (playable, "exercise " + e.id + " is playable/verifiable by the app");
        if (! e.isGate)
            check (e.id.startsWith ("EX-12."), "exercise " + e.id + " follows EX-12.<topico>.<n>");
    }

    // The lick exercise plays exactly the lick notes.
    for (const auto& topic : m12->lessons)
    {
        const Exercise* lickExercise = nullptr;
        for (const auto& e : m12->exercises)
            if (e.lessonId == topic.id && e.lickId == juce::String ("LK-12.") + topic.id)
                lickExercise = &e;
        if (lickExercise == nullptr)
            continue;

        const Lick* lk = nullptr;
        for (const auto& l : m12->licks)
            if (l.id == lickExercise->lickId)
                lk = &l;
        check (lk != nullptr, juce::String ("the lick exercise of topic ") + topic.id + " finds its lick");
        if (lk != nullptr)
        {
            std::vector<int> targetMidi;
            for (const auto& t : lickExercise->targets)
                targetMidi.push_back (t.midi);
            check (targetMidi == lk->notes,
                   juce::String ("the lick exercise of topic ") + topic.id
                       + " obliges exactly the lick notes");
        }
    }

    // --- Improvisation programme (docs/MUSIC.md, Etapa 12) ----------------
    {
        for (const auto& e : m12->exercises)
        {
            check (e.bedModelId.isNotEmpty(),
                   "exercise " + e.id + " declares its backing model (no bare scale)");
            const auto* model = course::harmony::findModel (e.bedModelId);
            check (model != nullptr,
                   "exercise " + e.id + " declares a catalogued backing model (" + e.bedModelId + ")");
            const auto* cadence = course::harmony::findCadence (e.cadenceId);
            check (cadence != nullptr,
                   "exercise " + e.id + " declares a catalogued cadence (" + e.cadenceId + ")");
            check (e.harmonicLevel >= 1 && e.harmonicLevel <= 7,
                   "exercise " + e.id + " declares a harmonic level P1..P7");
            check (! e.harmony.empty(), "exercise " + e.id + " carries the form it is judged against");

            // The cadence the topic teaches must be one the bed can deliver.
            if (model != nullptr && cadence != nullptr)
            {
                const auto compatible = course::harmony::compatibleCadences (e.bedModelId);
                check (std::find (compatible.begin(), compatible.end(), e.cadenceId) != compatible.end(),
                       "exercise " + e.id + " cites a cadence its bed can deliver ("
                           + e.bedModelId + " / " + e.cadenceId + ")");
            }

            // The bed the student hears is the declared model, chord by chord.
            const auto bed = course::backingArrangementFor (*m12, e);
            if (model != nullptr)
            {
                bool same = bed.chords.size() == model->chords.size();
                if (same)
                    for (std::size_t i = 0; i < model->chords.size(); ++i)
                    {
                        auto played = bed.chords[i].pitchClasses;
                        auto declaredChord = model->chords[i].pitchClasses;
                        std::sort (played.begin(), played.end());
                        std::sort (declaredChord.begin(), declaredChord.end());
                        if (played != declaredChord)
                            same = false;
                    }
                check (same, "exercise " + e.id + " plays exactly the bed it declares (" + e.bedModelId + ")");

                bool sameForm = e.harmony.size() == model->chords.size();
                if (sameForm)
                    for (std::size_t i = 0; i < model->chords.size(); ++i)
                        if (e.harmony[i].context.chordPitchClasses != model->chords[i].pitchClasses)
                            sameForm = false;
                check (sameForm, "exercise " + e.id + " grades against the declared form (" + e.bedModelId + ")");
            }
        }
    }

    // The (bed, cadence) pairs follow the Etapa 12 table of the programme.
    {
        struct Cell { const char* topic; const char* bed; const char* cadence; };
        const std::vector<Cell> cells {
            { "A", "H1", "C02" },  { "A", "H6", "C16" },  { "A", "H8", "C22" },
            { "B", "H2", "C01" },  { "B", "H7", "C18" },  { "B", "H9", "C23" },
            { "C", "H1", "C02" },  { "C", "H5", "C16" },  { "C", "H10", "C24" },
            { "D", "H1", "C02" },  { "D", "H5", "C16" },  { "D", "H12", "C10" },
            { "E", "H1", "C02" },  { "E", "H6", "C16" },  { "E", "H14", "C30" },
            { "F", "H8", "C22" },  { "F", "H9", "C23" },  { "F", "H16", "C27" },
            { "G", "H1", "C02" },  { "G", "H5", "C16" },  { "G", "H10", "C24" },
            { "H", "H12", "C09" }, { "H", "H13", "C10" }, { "H", "H14", "C29" },
            { "I", "H1", "C02" },  { "I", "H4", "C15" },  { "I", "H17", "C21" },
            { "J", "H13", "C10" }, { "J", "H17", "C21" }, { "J", "H15", "C24" },
        };

        for (const auto& cell : cells)
        {
            const Exercise* chosen = nullptr;
            for (const auto& e : m12->exercises)
                if (e.lessonId == cell.topic && e.bedModelId == cell.bed && ! e.isGate)
                    chosen = &e;

            check (chosen != nullptr,
                   juce::String ("topic ") + cell.topic + " uses the bed " + cell.bed
                       + " the Etapa 12 table prescribes");
            if (chosen != nullptr)
                check (chosen->cadenceId == cell.cadence,
                       juce::String ("topic ") + cell.topic + " exercise over " + cell.bed
                           + " cites the cadence " + cell.cadence);
        }
    }

    // The harmonic level is the difficulty of the form, so it is a function of
    // the bed: one chord is P1, two chords P3, a cycle of three to five chords
    // P4, the twelve-bar blues P5, a full form P6 and a modulating form P7. The
    // stage walks P1 -> P3 -> P4/P5 and never ends easier than it starts.
    auto expectedLevel = [] (const course::harmony::BackingModelDef& model)
    {
        const int chords = (int) model.chords.size();
        if (chords <= 1) return 1;
        if (chords == 2) return 3;
        if (chords <= 5) return 4;
        if (chords == 12) return 5;
        return model.code == "H16" ? 7 : 6;
    };

    for (const auto& e : m12->exercises)
        if (const auto* model = course::harmony::findModel (e.bedModelId))
            check (e.harmonicLevel == expectedLevel (*model),
                   "exercise " + e.id + " declares the level its bed has (P"
                       + juce::String (expectedLevel (*model)) + ")");
    for (const auto& topic : m12->lessons)
    {
        std::vector<int> levels;
        for (const auto& e : m12->exercises)
            if (e.lessonId == topic.id && ! e.isGate)
                levels.push_back (e.harmonicLevel);

        check ((int) levels.size() == 3, juce::String ("topic ") + topic.id + " has three exercises");
        if ((int) levels.size() != 3)
            continue;

        check (levels.back() >= levels.front(),
               juce::String ("topic ") + topic.id + " ends at least as hard as it starts");
        check (levels.back() >= 4,
               juce::String ("topic ") + topic.id + " ends on a form (P4 or harder)");
    }

    // The notes an exercise expects must fit the harmony it declares under them.
    for (const auto& e : m12->exercises)
    {
        if (e.targets.empty())
            continue;

        std::vector<int> allowed;
        for (const auto& segment : e.harmony)
            for (int pc : segment.context.scalePitchClasses)
                allowed.push_back (pc);

        bool fits = true;
        for (const auto& target : e.targets)
            if (std::find (allowed.begin(), allowed.end(), target.midi % 12) == allowed.end())
                fits = false;

        check (fits, "exercise " + e.id + " plays only notes the declared harmony accepts");
    }

    // Improvisation exercises (REQ-011/REQ-012) are graded by note role against
    // the form and are not gated by the grid.
    int improvCount = 0;
    for (const auto& e : m12->exercises)
        if (e.isImprovisation())
        {
            ++improvCount;
            check (! e.restNotes.chordPitchClasses.empty(),
                   "improvisation exercise " + e.id + " defines the opening context");
            check (! e.usesGrid, "improvisation exercise " + e.id + " is not grid-gated");
        }
    check (improvCount >= 10, "every topic ends with an improvisation over its form");

    // The blues topics declare the blues scale: the app must accept the blue
    // note it teaches (the chord scale alone would reject it).
    for (const auto& e : m12->exercises)
        if (e.id == "EX-12.H.1" || e.id == "EX-12.J.1" || e.isGate)
        {
            bool blueNote = false;
            for (const auto& segment : e.harmony)
                if (std::find (segment.context.scalePitchClasses.begin(),
                               segment.context.scalePitchClasses.end(), 3)
                        != segment.context.scalePitchClasses.end())
                    blueNote = true;
            check (blueNote, "exercise " + e.id + " accepts the blue note (Eb) it teaches");
        }

    // Explanation: >=5 pages per topic, image, table, audio and score with audio.
    auto detailChars = [] (const LessonBlock& topic)
    {
        int total = 0;
        for (const auto& item : topic.detail)
        {
            total += item.text.length();
            for (const auto& cell : item.columns)
                total += cell.length();
            for (const auto& row : item.rows)
                for (const auto& cell : row)
                    total += cell.length();
        }
        return total;
    };

    for (const auto& topic : m12->lessons)
    {
        const int chars = detailChars (topic);
        check (chars >= content::minTopicChars,
               juce::String ("topic ") + topic.id + " has at least "
                   + juce::String (content::minPages) + " pages (" + juce::String (chars) + " chars)");

        int images = 0, tables = 0, audios = 0, scores = 0;
        for (const auto& item : topic.detail)
        {
            if (item.kind == ContentKind::image) ++images;
            else if (item.kind == ContentKind::table) ++tables;
            else if (item.kind == ContentKind::audio) ++audios;
            else if (item.kind == ContentKind::score) ++scores;

            if (item.kind == ContentKind::image || item.kind == ContentKind::score)
                check (content::diagramExists (item.imageName),
                       juce::String ("topic ") + topic.id + " references the image '"
                           + item.imageName + "'");

            if (item.kind == ContentKind::audio || item.kind == ContentKind::score)
            {
                check (! item.notes.empty(),
                       juce::String ("topic ") + topic.id + " has a playable example");
                for (const int midi : item.notes)
                    check (midi >= 0 && midi <= 127,
                           juce::String ("topic ") + topic.id + " example uses a valid MIDI note");
            }

            if (item.kind == ContentKind::score)
            {
                const content::scoreNotes::Entry* drawn = nullptr;
                for (const auto& entry : content::scoreNotes::all())
                    if (item.imageName == entry.stem)
                        drawn = &entry;
                check (drawn != nullptr,
                       juce::String ("score '") + item.imageName + "' has a recorded score image");
                if (drawn != nullptr)
                    check (drawn->notes == item.notes,
                           juce::String ("score '") + item.imageName
                               + "' plays exactly the notes its image draws");
            }
        }
        check (images >= 1, juce::String ("topic ") + topic.id + " has at least one image");
        check (tables >= 1, juce::String ("topic ") + topic.id + " has at least one table");
        check (audios >= 1, juce::String ("topic ") + topic.id + " demonstrates with audio (REQ-004)");
        check (scores >= 1, juce::String ("topic ") + topic.id + " has a score with its audio (REQ-004)");
    }

    // Patterns, guitarists and curated apostilas (REQ-006/REQ-007/REQ-010).
    check (m12->practice.patternId.isNotEmpty(), "module 12 cites a pattern");
    check (! m12->practice.patternUse.isEmpty(), "module 12 explains how the pattern is used");
    check (! m12->practice.guitarists.isEmpty(), "module 12 cites at least one guitarist");
    check (! m12->sources.isEmpty(), "module 12 cites its curated apostilas (REQ-006)");

    // The gate closes the module: the topic J lick on the grid at the target BPM.
    bool hasGate = false;
    for (const auto& e : m12->exercises)
        if (e.isGate)
        {
            hasGate = true;
            check (e.lickId == "LK-12.J", "module 12 gate plays the topic J lick");
            check (e.usesGrid, "module 12 gate is graded against the grid");
            check (! e.targets.empty(), "module 12 gate has playable targets");
            check (e.targetBpm == 104, "module 12 gate runs at the module's target BPM");
        }
    check (hasGate, "module 12 has a gate exercise");
    check (m12->gateChallenge.containsIgnoreCase ("104"),
           "module 12 gate challenge names the target BPM");

    // The bed always has a progression to play (never silence).
    for (const auto& e : m12->exercises)
        check (! course::backingProgressionFor (*m12, e).empty(),
               juce::String ("exercise ") + e.id + " has a backing progression");
}

// Monitoring: the captured input must reach the output, otherwise the student
// plays and hears nothing (client, 2026-11-18). Exercises the real mixing helper.
void testMonitorMix()
{
    std::cout << "Monitor mix (input -> output)\n";
    using namespace cursomusica;

    constexpr int numSamples = 8;

    // Input carries a known ramp; the metronome/backing already occupy the
    // outputs, so monitoring must ADD to what is there, never replace it.
    float input[numSamples] = { 0.10f, -0.20f, 0.30f, -0.40f, 0.50f, -0.60f, 0.70f, -0.80f };
    float left[numSamples] = {};
    float right[numSamples] = {};
    for (int i = 0; i < numSamples; ++i)
        left[i] = right[i] = 0.05f; // the metronome click already in the buffer

    float* outputs[2] = { left, right };
    monitor::addToOutputs (outputs, 2, input, numSamples, 1.0f);

    bool leftOk = true, rightOk = true;
    for (int i = 0; i < numSamples; ++i)
    {
        const float expected = 0.05f + input[i];
        if (std::abs (left[i] - expected) > 1.0e-6f) leftOk = false;
        if (std::abs (right[i] - expected) > 1.0e-6f) rightOk = false;
    }

    check (leftOk, "monitor: the input is added to the left output");
    check (rightOk, "monitor: the input is added to the right output");

    // The gain scales the monitored signal only.
    float scaled[numSamples] = {};
    float* one[1] = { scaled };
    monitor::addToOutputs (one, 1, input, numSamples, 0.5f);
    check (std::abs (scaled[2] - 0.30f * 0.5f) < 1.0e-6f,
           "monitor: the gain scales the monitored signal");

    // Silence must stay silent, and a null input must be a no-op (no crash).
    float untouched[numSamples] = {};
    float* nullOut[1] = { untouched };
    monitor::addToOutputs (nullOut, 1, nullptr, numSamples, 1.0f);
    bool untouchedOk = true;
    for (float value : untouched)
        if (std::abs (value) > 1.0e-9f) untouchedOk = false;
    check (untouchedOk, "monitor: a null input leaves the output untouched");

    // Zero gain is a no-op (monitoring muted without changing the mix).
    float muted[numSamples] = {};
    float* mutedOut[1] = { muted };
    monitor::addToOutputs (mutedOut, 1, input, numSamples, 0.0f);
    bool mutedOk = true;
    for (float value : muted)
        if (std::abs (value) > 1.0e-9f) mutedOk = false;
    check (mutedOk, "monitor: zero gain leaves the output untouched");

    // A null output channel is skipped while the others still receive audio.
    float present[numSamples] = {};
    float* mixed[2] = { nullptr, present };
    monitor::addToOutputs (mixed, 2, input, numSamples, 1.0f);
    check (std::abs (present[0] - input[0]) < 1.0e-6f,
           "monitor: a null output channel is skipped, the other still receives audio");
}

// The backing bed must follow the metronome's andamento (client, 2026-11-18).
// Both are clocked parts; started together they must agree on where the beat is.
// Four clicks per chord change is the observable proof that they share a clock.
void testTransportAlignment()
{
    std::cout << "Transport alignment (metronome <-> backing)\n";
    using namespace cursomusica;

    constexpr double sampleRate = 48000.0;
    constexpr int blockSize = 256;

    Metronome metronome;
    metronome.prepare (sampleRate);
    metronome.setBpm (120.0);
    metronome.setBeatsPerBar (4);
    metronome.setSubdivision (course::TempoGrid::Subdivision::quarter);
    metronome.setGain (1.0f);

    BackingTrack backing;
    backing.prepare (sampleRate);
    backing.setGain (1.0f);
    backing.setProgression ({ { { 9, 0, 4, 7 }, 45 }, { { 2, 5, 9, 0 }, 50 } });
    backing.setBpm (120.0);

    juce::AudioBuffer<float> buffer (2, blockSize);

    auto renderBoth = [&] (double seconds)
    {
        const int blocks = (int) (sampleRate * seconds / blockSize);
        for (int b = 0; b < blocks; ++b)
        {
            buffer.clear();
            metronome.process (buffer, blockSize);
            backing.process (buffer, blockSize);
        }
    };

    // Started together, both must begin on the very first sample: one click in
    // the first block and the first chord already sounding.
    metronome.reset();
    backing.reset();
    metronome.setRunning (true);
    backing.setRunning (true);

    buffer.clear();
    metronome.process (buffer, blockSize);
    backing.process (buffer, blockSize);
    check (metronome.getBeatCount() == 1, "transport: the metronome clicks on the first sample after a restart");
    check (backing.getCurrentChordIndex() == 0, "transport: the backing starts on the first chord after a restart");
    check (buffer.getMagnitude (0, blockSize) > 0.001f, "transport: both parts sound from the first block");

    // Just before the bar ends: 4 clicks (0, 0.5, 1.0, 1.5 s), still the first
    // chord. 4 clicks per bar is exactly the 4/4 the backing assumes.
    renderBoth (1.9);
    check (metronome.getBeatCount() == 4, "transport: four clicks fit one bar");
    check (backing.getCurrentChordIndex() == 0, "transport: the chord holds for the whole bar");

    // Past the bar line: the fifth click and the chord change land together.
    renderBoth (0.2);
    check (metronome.getBeatCount() == 5, "transport: the fifth click opens the second bar");
    check (backing.getCurrentChordIndex() == 1, "transport: the chord changes on the downbeat, with the click");

    metronome.setRunning (false);
    backing.setRunning (false);
}

// The student must be able to practise the same material in all twelve keys
// (client, 2026-11-25). Transposing the bed alone would be a trap: the expected
// notes have to move with it, otherwise a student who plays the new key
// correctly is failed. Everything below is the pure helper the panel uses.
void testKeyTransposition()
{
    std::cout << "Key transposition (12 keys)\n";
    using namespace cursomusica;
    using namespace cursomusica::course;

    // Distances wrap into 0..11 and pitch classes stay in range.
    check (semitonesUpTo (9, 0) == 3, "key: A up to C is 3 semitones");
    check (semitonesUpTo (0, 11) == 11, "key: C up to B is 11 semitones");
    check (semitonesUpTo (4, 4) == 0, "key: the same key is 0 semitones");
    check (transposedPitchClasses ({ 9, 0, 4, 7 }, 3) == std::vector<int> { 0, 3, 7, 10 },
           "key: Am7 moved up 3 semitones is Cm7");
    check (wrapPitchClass (-1) == 11 && wrapPitchClass (12) == 0,
           "key: pitch classes wrap both ways");

    // The bed moves its bass with the chord, and the tonic comes from the bed.
    BackingChord am7;
    am7.pitchClasses = { 9, 0, 4, 7 };
    am7.bassMidi = 45;

    const auto cm7 = transposedChord (am7, 3);
    check (cm7.bassMidi == 48, "key: the bass moves with the chord");
    check (cm7.pitchClasses == std::vector<int> { 0, 3, 7, 10 }, "key: the chord tones move");
    check (tonicPitchClass ({ am7 }) == 9, "key: the tonic is the bass of the first chord");
    check (tonicPitchClass ({}) == -1, "key: no harmony has no tonic");

    const auto* m11 = ModuleCatalog::findModule (11);
    check (m11 != nullptr, "key: module 11 exists");
    if (m11 == nullptr)
        return;

    // A played exercise: the notes the student must produce move, the identity
    // of the exercise does not.
    const Exercise* played = nullptr;
    for (const auto& e : m11->exercises)
        if (! e.isQuiz() && ! e.targets.empty() && ! e.isImprovisation())
        {
            played = &e;
            break;
        }

    check (played != nullptr, "key: module 11 has a played exercise with targets");
    if (played != nullptr)
    {
        // One semitone so the old key cannot accidentally share a note with the
        // new one; the check below relies on that.
        const int semitones = 1;
        const auto moved = transposedExercise (*played, semitones);

        check (moved.targets.size() == played->targets.size(), "key: the target count is kept");
        bool allMoved = true;
        for (std::size_t i = 0; i < moved.targets.size(); ++i)
            if (moved.targets[i].midi != played->targets[i].midi + semitones)
                allMoved = false;
        check (allMoved, "key: every target note moves by the transposition");
        check (moved.id == played->id && moved.title == played->title,
               "key: the exercise keeps its identity");

        auto asPlayed = [] (const std::vector<TargetNote>& notes)
        {
            std::vector<NoteEvent> events;
            events.reserve (notes.size());
            for (const auto& note : notes)
            {
                NoteEvent event;
                event.midi = note.midi;
                events.push_back (event);
            }
            return events;
        };

        const auto inNewKey = evaluator::evaluateSequence (moved.targets,
                                                           asPlayed (moved.targets));
        check (inNewKey.passed, "key: playing the material in the new key passes");

        const auto inOldKey = evaluator::evaluateSequence (moved.targets,
                                                           asPlayed (played->targets));
        check (! inOldKey.passed, "key: playing the old key against the new key fails");
    }

    // An improvisation context moves its chord and its scale together, so the
    // rest notes stay rest notes in the new key.
    const Exercise* improv = nullptr;
    for (const auto& e : m11->exercises)
        if (e.isImprovisation())
        {
            improv = &e;
            break;
        }

    check (improv != nullptr, "key: module 11 has an improvisation exercise");
    if (improv != nullptr)
    {
        const int semitones = 5;
        const auto moved = transposedExercise (*improv, semitones);

        check (moved.restNotes.chordPitchClasses
                   == transposedPitchClasses (improv->restNotes.chordPitchClasses, semitones),
               "key: the improvisation chord moves");
        check (moved.restNotes.scalePitchClasses
                   == transposedPitchClasses (improv->restNotes.scalePitchClasses, semitones),
               "key: the improvisation scale moves with it");
        check (moved.restNotes.scalePitchClasses.size()
                   == improv->restNotes.scalePitchClasses.size(),
               "key: the scale keeps every degree");
        check (moved.isImprovisation(), "key: the moved exercise is still an improvisation");
    }

    // An interval is a distance, not a pitch: it must not transpose, or the
    // module 2 exercises would ask for a different interval in each key.
    if (const auto* m2 = ModuleCatalog::findModule (2))
        for (const auto& e : m2->exercises)
            if (e.interval.semitones > 0)
            {
                const auto moved = transposedExercise (e, 7);
                check (moved.interval.semitones == e.interval.semitones,
                       "key: an interval does not transpose");
                break;
            }

    // Zero semitones is the identity, so the default path changes nothing.
    if (played != nullptr)
    {
        const auto same = transposedExercise (*played, 0);
        check (same.targets.size() == played->targets.size()
                   && (same.targets.empty() || same.targets.front().midi == played->targets.front().midi),
               "key: 0 semitones leaves the exercise untouched");
    }
}

// The bed must sound like the harmony and the style the topic teaches instead of
// the same generic vamp in every topic (client, 2026-11-18). Both choices are
// pure functions, so they are asserted directly; the audio side is asserted by
// rendering the real BackingTrack.
void testBackingArrangement()
{
    std::cout << "Backing arrangement (topic harmony + style)\n";
    using namespace cursomusica;
    using namespace cursomusica::course;

    // Module 8 topic F is the modal-borrowing topic: its example plays a borrowed
    // Fm over C, so the bed must not fall back to the module gate vamp.
    const auto* module8 = ModuleCatalog::findModule (8);
    check (module8 != nullptr, "arrangement: module 8 exists");
    if (module8 == nullptr)
        return;

    const Exercise* borrowed = nullptr;
    for (const auto& e : module8->exercises)
        if (e.lessonId == "F" && e.chordProgression.empty()
            && e.restNotes.chordPitchClasses.empty() && ! e.isQuiz())
        {
            borrowed = &e;
            break;
        }

    check (borrowed != nullptr, "arrangement: module 8 topic F has an exercise without its own chords");
    if (borrowed != nullptr)
    {
        const auto arrangement = backingArrangementFor (*module8, *borrowed);

        auto hasChord = [&] (std::initializer_list<int> pcs)
        {
            for (const auto& chord : arrangement.chords)
            {
                bool all = true;
                for (int pc : pcs)
                    if (std::find (chord.pitchClasses.begin(), chord.pitchClasses.end(), pc)
                        == chord.pitchClasses.end())
                    {
                        all = false;
                        break;
                    }
                if (all)
                    return true;
            }
            return false;
        };

        check (! arrangement.chords.empty(), "arrangement: the bed always has harmony");
        check (hasChord ({ 5, 8, 0 }),
               "arrangement: module 8 topic F gets the borrowed Fm from its own example");
        check (arrangement.style == BackingStyle::rock,
               "arrangement: a harmony topic uses the rock/pop bed");
    }

    // A bossa/samba exercise asks for the samba bed, by its own wording.
    Exercise bossa;
    bossa.title = "Tocar o ii-V-I em estilo de bossa";
    check (backingStyleFor (bossa) == BackingStyle::samba,
           "arrangement: a bossa exercise selects the samba bed");

    Exercise rock;
    rock.title = "Tocar a escala maior ascendente";
    check (backingStyleFor (rock) == BackingStyle::rock,
           "arrangement: a plain exercise keeps the rock/pop bed");

    // A topic with no chord example falls back to the module gate vamp, so the
    // bed still has harmony (never empty).
    if (const auto* module1 = ModuleCatalog::findModule (1))
        for (const auto& e : module1->exercises)
            if (e.chordProgression.empty() && e.restNotes.chordPitchClasses.empty()
                && ! e.isQuiz() && e.targets.size() > 3)
            {
                const auto arrangement = backingArrangementFor (*module1, e);
                check (! arrangement.chords.empty(),
                       "arrangement: a melodic exercise still gets a harmony to play over");
                break;
            }
}

// Both styles must actually play their instruments: the rock bed a keyboard pad
// plus a guitar riff, the samba bed a violao/cavaquinho plus percussion. The peak
// of the plucked pool proves the second instrument is not silent.
void testBackingStyles()
{
    std::cout << "Backing styles (rock / samba)\n";
    using namespace cursomusica;

    constexpr double sampleRate = 48000.0;
    constexpr int blockSize = 256;

    BackingTrack backing;
    backing.prepare (sampleRate);
    backing.setGain (1.0f);
    backing.setBpm (100.0);
    backing.setProgression ({ { { 9, 0, 4, 7 }, 45 }, { { 2, 5, 9, 0 }, 50 } });

    juce::AudioBuffer<float> buffer (2, blockSize);
    auto render = [&] (int blocks)
    {
        float peak = 0.0f;
        for (int b = 0; b < blocks; ++b)
        {
            buffer.clear();
            backing.process (buffer, blockSize);
            peak = juce::jmax (peak, buffer.getMagnitude (0, blockSize));
        }
        return peak;
    };

    check (backing.getStyle() == BackingTrack::Style::rock, "style: the bed defaults to rock/pop");

    backing.setStyle (BackingTrack::Style::rock);
    backing.setRunning (true);
    const float rockPeak = render (40);
    const float rockPad = backing.takePadPeak();
    const float rockGuitar = backing.takeGuitarPeak();
    check (rockPeak > 0.001f && rockPeak <= 1.0f, "style: the rock bed sounds and does not clip");
    check (rockPad > 0.0f, "style: the rock bed plays the keyboard pad");
    check (rockGuitar > 0.0f, "style: the rock bed plays a guitar riff");

    backing.setRunning (false);
    backing.setStyle (BackingTrack::Style::samba);
    check (backing.getStyle() == BackingTrack::Style::samba, "style: the samba bed can be selected");
    backing.reset();
    backing.setRunning (true);
    const float sambaPeak = render (40);
    const float sambaViolao = backing.takePadPeak();
    const float sambaCavaquinho = backing.takeGuitarPeak();
    check (sambaPeak > 0.001f && sambaPeak <= 1.0f, "style: the samba bed sounds and does not clip");
    check (sambaViolao > 0.0f, "style: the samba bed plays the violao 7 voicing");
    check (sambaCavaquinho > 0.0f, "style: the samba bed plays the cavaquinho");

    // Level raises the density but must never push the mix into clipping.
    backing.setRunning (false);
    backing.reset();
    backing.setLevel (4);
    backing.setRunning (true);
    const float loudPeak = render (40);
    check (backing.getLevel() == 4, "style: the bed takes the module level");
    check (loudPeak <= 1.0f, "style: the densest level still does not clip");

    backing.setLevel (0);
    check (backing.getLevel() == 1, "style: the level is clamped to 1..4");
    backing.setRunning (false);
}

// The backing track is a real-time audio component, so it is exercised on the
// real code path (no mocks): render blocks through process() and inspect the
// samples it produces.
void testBackingTrack()
{
    std::cout << "BackingTrack\n";
    using namespace cursomusica;

    constexpr double sampleRate = 48000.0;
    constexpr int blockSize = 256;

    BackingTrack backing;
    backing.prepare (sampleRate);
    backing.setGain (1.0f);

    juce::AudioBuffer<float> buffer (2, blockSize);

    auto render = [&] (int blocks)
    {
        float peak = 0.0f;
        for (int b = 0; b < blocks; ++b)
        {
            buffer.clear();
            backing.process (buffer, blockSize);
            peak = juce::jmax (peak, buffer.getMagnitude (0, blockSize));
        }
        return peak;
    };

    // Stopped: must stay silent, even with a progression loaded.
    backing.setProgression ({ { { 9, 0, 4, 7 }, 45 } });
    check (backing.hasProgression(), "backing track accepts a progression");
    check (render (4) <= 1.0e-6f, "backing track is silent while stopped");

    // Running: must produce audible signal.
    backing.setRunning (true);
    const float peak = render (20);
    check (peak > 0.001f, "backing track produces signal while running");
    check (peak <= 1.0f, "backing track does not clip at unity gain");

    // An empty progression stops the sound.
    backing.setProgression ({});
    backing.reset();
    check (! backing.hasProgression(), "backing track drops an empty progression");
    check (render (4) <= 1.0e-6f, "backing track is silent without a progression");

    // The tempo reaches the component and the chord advances one bar at a time.
    backing.setProgression ({ { { 9, 0, 4, 7 }, 45 }, { { 2, 5, 9, 0 }, 50 } });
    backing.setBpm (120.0);
    checkClose (backing.getBpm(), 120.0, 0.001, "backing track takes the exercise BPM");

    backing.reset();
    backing.setRunning (true);
    render (2);
    check (backing.getCurrentChordIndex() == 0, "backing track starts on the first chord");

    // At 120 BPM a bar is 2 s = 96000 samples; render past it and the chord must
    // have moved to the second.
    render ((int) (sampleRate * 2.2 / blockSize));
    check (backing.getCurrentChordIndex() == 1, "backing track advances to the next chord after a bar");

    backing.setRunning (false);
    check (render (4) <= 1.0e-6f, "backing track stops when turned off");

    // Faster tempo advances the chord sooner: 240 BPM halves the bar.
    backing.setBpm (240.0);
    backing.reset();
    backing.setRunning (true);
    render ((int) (sampleRate * 1.2 / blockSize));
    check (backing.getCurrentChordIndex() == 1, "backing track follows the BPM for the bar length");

    // Swapping to a progression with the same chord count must still reach the
    // audio thread: two different 4-chord vamps are different harmony. The
    // sounding mask proves which chord the callback actually adopted (the index
    // alone would match even if the swap were dropped).
    backing.setBpm (120.0);
    backing.setProgression ({ { { 9, 0, 4, 7 }, 45 }, { { 2, 5, 9, 0 }, 50 },
                              { { 5, 9, 0, 4 }, 43 }, { { 7, 11, 2, 5 }, 47 } });
    backing.reset();
    render (2);
    check (backing.getCurrentChordIndex() == 0, "backing track restarts on the first chord");
    check (backing.getCurrentChordMask() == ((1u << 9) | (1u << 0) | (1u << 4) | (1u << 7)),
           "backing track sounds the first chord of the first vamp");

    backing.setProgression ({ { { 0, 4, 7 }, 48 }, { { 5, 9, 0 }, 41 },
                              { { 7, 11, 2 }, 43 }, { { 0, 4, 7 }, 48 } });
    render (2);
    check (backing.getCurrentChordMask() == ((1u << 0) | (1u << 4) | (1u << 7)),
           "backing track adopts a new progression with the same chord count");
    render ((int) (sampleRate * 2.2 / blockSize));
    check (backing.getCurrentChordIndex() == 1,
           "backing track keeps advancing after adopting the new progression");
    check (backing.getCurrentChordMask() == ((1u << 5) | (1u << 9) | (1u << 0)),
           "backing track sounds the second chord of the adopted vamp");

    backing.setRunning (false);

    // The client heard "sem acordes na harmonia": the keyboard sat 5x below the
    // kick and its envelope died before beat 3, so the bed sounded like drums
    // alone. The harmony must now be audible AND last the whole bar.
    {
        BackingTrack harmony;
        harmony.prepare (sampleRate);
        harmony.setGain (1.0f);
        harmony.setBpm (100.0);
        harmony.setProgression ({ { { 9, 0, 4, 7 }, 45 } }); // Am7
        harmony.setRunning (true);

        const double beatSamples = sampleRate * 60.0 / 100.0;
        float firstBeatPeak = 0.0f, lastBeatPeak = 0.0f, overallPeak = 0.0f;
        const int blocksPerBeat = (int) (beatSamples / blockSize);
        const int beats = 4;

        for (int beat = 0; beat < beats; ++beat)
        {
            float beatPeak = 0.0f;
            for (int b = 0; b < blocksPerBeat; ++b)
            {
                buffer.clear();
                harmony.process (buffer, blockSize);
                beatPeak = juce::jmax (beatPeak, harmony.takePadPeak());
                overallPeak = juce::jmax (overallPeak, buffer.getMagnitude (0, blockSize));
            }
            if (beat == 0) firstBeatPeak = beatPeak;
            if (beat == beats - 1) lastBeatPeak = beatPeak;
        }

        check (firstBeatPeak > 0.05f, "backing track: the chord is audible on the downbeat");
        // Before the fix the chord was at 0,25% of its level by the end of the
        // bar; holding it means beat 4 is within 25% of beat 1.
        check (lastBeatPeak > firstBeatPeak * 0.75f,
               "backing track: the chord sustains to the last beat of the bar");
        check (firstBeatPeak < overallPeak,
               "backing track: the chord sits under the peak of the full mix");

        // One pool per part: a held 4-note pad must never take a drum voice.
        // Rendering many bars at a fast tempo used to drop up to 19% of the notes.
        for (double fastBpm : { 180.0, 240.0 })
        {
            BackingTrack fast;
            fast.prepare (sampleRate);
            fast.setGain (1.0f);
            fast.setBpm (fastBpm);
            fast.setProgression ({ { { 9, 0, 4, 7 }, 45 } });
            fast.setRunning (true);

            float padPeak = 0.0f;
            const int fastBlocks = (int) (sampleRate * (240.0 / fastBpm) / blockSize);
            for (int b = 0; b < fastBlocks; ++b)
            {
                buffer.clear();
                fast.process (buffer, blockSize);
                padPeak = juce::jmax (padPeak, fast.takePadPeak());
            }

            check (padPeak > 0.05f,
                   juce::String ("backing track: the chord still sounds at ")
                       + juce::String (fastBpm) + " BPM");
        }
    }
}

void testUserAccounts()
{
    std::cout << "UserAccounts\n";
    using namespace cursomusica::data;

    auto properties = makeTempSettings();
    LocalDataStore store (*properties);

    const auto bootstrapFile = makeTempBootstrapFile();
    bootstrapFile.deleteFile();
    Bootstrap bootstrap (bootstrapFile);

    UserAccounts accounts (store, bootstrap);
    accounts.clearAll();
    accounts.setIterationsForTesting (1000);

    const auto accountFor = [&store] (const juce::String& name)
    {
        for (const auto& account : store.loadAccounts())
            if (account.username == name)
                return account;

        return AccountRecord {};
    };

    // ---- user name and password rules (REQ-025)
    check (UserAccounts::validateUsername ("").isNotEmpty(), "an empty user name is refused");
    check (UserAccounts::validateUsername ("ab").isNotEmpty(), "a user name shorter than 3 is refused");
    check (UserAccounts::validateUsername ("ana silva").isNotEmpty(), "spaces in the user name are refused");
    check (UserAccounts::validateUsername ("joao!").isNotEmpty(), "punctuation other than . _ - is refused");
    check (UserAccounts::validateUsername (juce::String::fromUTF8 ("joão")).isNotEmpty(),
           "accented letters are refused (the name is a login key, not a display name)");
    check (UserAccounts::validateUsername ("ana_92").isEmpty(), "a plain user name is accepted");
    check (UserAccounts::validateUsername ("ana.silva-2").isEmpty(), "dots and hyphens are accepted");
    check (UserAccounts::validateUsername (juce::String::repeatedString ("a", 30)).isNotEmpty(),
           "a user name longer than 24 is refused");

    check (UserAccounts::validatePassword ("").isNotEmpty(), "an empty password is refused");
    check (UserAccounts::validatePassword ("12345").isNotEmpty(), "a password shorter than 6 is refused");
    check (UserAccounts::validatePassword ("123456").isEmpty(), "a 6-character password is accepted");
    check (UserAccounts::validatePassword (juce::String::repeatedString ("x", 65)).isNotEmpty(),
           "a password longer than 64 is refused");

    // ---- registration
    check (! accounts.hasUsers(), "a clean store has no accounts");
    check (accounts.getCurrentUser().isEmpty(), "nobody is signed in after a wipe");

    check (accounts.registerUser ("ana", "segredo1", "segredo2").isNotEmpty(),
           "a mismatched confirmation is refused");
    check (! accounts.hasUsers(), "a refused registration creates nothing");

    check (accounts.registerUser ("ana", "segredo1", "segredo1").isEmpty(),
           "a valid registration succeeds");
    check (accounts.hasUsers(), "the account exists after registration");
    check (accounts.getLastUsername() == "ana", "the last user is remembered for the next login");
    check (accounts.getCurrentUser() == "ana", "registering signs the student in");

    // ---- the password is never stored in the clear
    const auto ana = accountFor ("ana");

    check (ana.hash.isNotEmpty() && ana.salt.isNotEmpty(), "the digest and the salt are stored");
    check (! ana.hash.contains ("segredo1"), "the stored digest is not the password");
    check (! ana.displayName.contains ("segredo"), "no stored field carries the password");
    check (ana.iterations == 1000, "the hashing cost is stored with the digest");
    check (ana.salt != ana.hash, "salt and digest are different values");

    // ---- duplicates are refused, case-insensitively
    check (accounts.registerUser ("ana", "outrasenha", "outrasenha").isNotEmpty(),
           "a duplicate user name is refused");
    check (accounts.registerUser ("ANA", "outrasenha", "outrasenha").isNotEmpty(),
           "a duplicate with different case is refused");

    // ---- authentication
    check (accounts.authenticate ("ana", "segredo1"), "the right password signs in");
    check (accounts.authenticate ("ANA", "segredo1"), "the user name is case-insensitive");
    check (! accounts.authenticate ("ana", "segredo2"), "a wrong password is refused");
    check (! accounts.authenticate ("ana", ""), "an empty password is refused");
    check (! accounts.authenticate ("ninguem", "segredo1"), "an unknown user is refused");

    // ---- two accounts with the same password get different digests
    check (accounts.registerUser ("bia", "segredo1", "segredo1").isEmpty(), "a second account is created");

    const auto bia = accountFor ("bia");

    check (bia.salt != ana.salt, "each account gets its own salt");
    check (bia.hash != ana.hash, "the same password produces a different digest per account");
    check (accounts.authenticate ("bia", "segredo1") && accounts.authenticate ("ana", "segredo1"),
           "both accounts keep working with the same password");

    // ---- session lives in the bootstrap, not in the shared store
    accounts.setCurrentUser ("ana");
    check (accounts.getCurrentUser() == "ana", "the session remembers the signed-in user");
    {
        UserAccounts reopened (store, bootstrap);
        check (reopened.getCurrentUser() == "ana", "the session survives a new instance");
    }
    accounts.setCurrentUser ({});
    check (accounts.getCurrentUser().isEmpty(), "signing out clears the session");

    // ---- progress is per account (REQ-025)
    {
        cursomusica::course::ProgressStore anaProgress (store, "ana");
        anaProgress.setUnlockAll (false);
        anaProgress.recordGateResult (1, true);
        anaProgress.recordExerciseResult ("EX-13.A.1", 80);

        cursomusica::course::ProgressStore biaProgress (store, "bia");
        biaProgress.setUnlockAll (false);

        check (anaProgress.getHighestPassedModule() == 1, "the first account keeps its own gate result");
        check (biaProgress.getHighestPassedModule() == 0, "another account starts from zero");
        check (anaProgress.getExerciseAccuracy ("EX-13.A.1") == 80,
               "the first account keeps its own exercise percentage");
        check (biaProgress.getExerciseAccuracy ("EX-13.A.1") == -1,
               "another account does not see the first one's percentage");

        // The legacy single-profile record is untouched by a named profile.
        cursomusica::course::ProgressStore legacy (store);
        legacy.setUnlockAll (false);
        check (legacy.getHighestPassedModule() != 1,
               "a named profile does not write into the legacy keys");

        anaProgress.reset();
        biaProgress.reset();
        legacy.reset();
    }

    // ---- wipe
    accounts.clearAll();
    check (! accounts.hasUsers(), "clearing removes every account");
    check (accounts.getLastUsername().isEmpty(), "clearing forgets the last user");
    check (accounts.getCurrentUser().isEmpty(), "clearing ends the session");
}

int main()
{
    testNoteMath();
    testEvaluator();
    testTempoGrid();
    testQuizSession();
    testPracticeSession();
    testTempoGate();
    testProgression();
    testAudioPortClassifier();
    testPluginSearchPaths();
    testPluginChainModel();
    testPairedSlots();
    testPitchDetector();
    testIntervals();
    testIntervalEvaluation();
    testApostilaLabels();
    testModuleCatalog();
    testModule2();
    testModule3();
    testModule4();
    testModule5();
    testModule6();
    testModule7();
    testModule8();
    testModule9();
    testModule10();
    testModule11();
    testModule12();
    testModule13();
    testLickProvenance();
    testMonitorMix();
    testTransportAlignment();
    testKeyTransposition();
    testBackingArrangement();
    testBackingStyles();
    testBackingTrack();
    testRestNotes();
    testHarmonyLibrary();
    testImprovisationTimeline();
    testProgressDatabase();
    testProgressStore();
    testSharedSettings();
    testDeviceSettings();
    testExerciseFilter();
    testBootstrap();
    testUserAccounts();

    std::cout << "\n" << (checks - failures) << "/" << checks << " checks passed\n";
    if (failures > 0)
    {
        std::cout << failures << " FAILED\n";
        return 1;
    }

    std::cout << "ALL TESTS PASSED\n";
    return 0;
}
