; CursoMusica Windows installer (NSIS)
; Owned by devops. Requirements: REQ-014 (choose install directory, ready to
; use) and REQ-013 (test builds unlock all modules).
;
; Paths are resolved relative to this script, so the build first stages the
; artefacts under dist/app/ (see build-installer.sh and the release workflow).
; makensis does not resolve "..", which is why nothing here climbs out of the
; deploy/windows directory.

Unicode true
!include "MUI2.nsh"
!include "LogicLib.nsh"
!include "nsDialogs.nsh"

; NSIS resolves File/OutFile relative to different directories depending on the
; platform (the script's directory on Linux, the current directory on Windows),
; so the callers pass absolute paths with -DAPPEXE= and -DOUTFILE=. The defaults
; below are only for a local run from the repository root.
!ifndef APPEXE
!define APPEXE "build/CursoMusica_artefacts/Release/Curso Musica Studio.exe"
!endif
!ifndef OUTFILE
!define OUTFILE "instalador/Instalador CursoMusica.exe"
!endif
!ifndef RUNTIMEDIR
!define RUNTIMEDIR "build/runtime"
!endif
!ifndef APPICON
!define APPICON "Assets/AppIcon.ico"
!endif
!ifndef DBCHECKSCRIPT
!define DBCHECKSCRIPT "deploy/windows/ensure-database.ps1"
!endif
!ifndef CONFIGSCRIPT
!define CONFIGSCRIPT "deploy/windows/configure-storage.ps1"
!endif
!ifndef MIGRATOREXE
!define MIGRATOREXE "build/CursoMusicaMigrator_artefacts/Release/CursoMusicaMigrator.exe"
!endif

; Installer/uninstaller icon and the icon the shortcuts point at. NSIS resolves
; these against the script's directory, so the release workflow passes an
; absolute -DAPPICON= (the default below only works when makensis runs from the
; repository root).
Icon "${APPICON}"
UninstallIcon "${APPICON}"
!define MUI_ICON "${APPICON}"
!define MUI_UNICON "${APPICON}"

!define APP_NAME "CursoMusica"
; The executable keeps the JUCE PRODUCT_NAME ("Curso Musica Studio").
!define APP_EXE "Curso Musica Studio.exe"
; The .ico is staged next to the .exe and used for the shortcuts, so the
; desktop/Start menu entries show the logo before the shell has indexed the exe.
!define APP_ICON "AppIcon.ico"
!define APP_VERSION "0.1.0"
!define COMPANY "CursoMusica"

Var DbUser
Var DbPassword
Var DbSavePassword
Var DbUserField
Var DbPasswordField
Var DbSavePasswordCheck

Name "${APP_NAME}"
; The deliverable name the team asked for: "Instalador CursoMusica.exe".
OutFile "${OUTFILE}"
; Default install directory; the MUI Directory page lets the user change it
; (REQ-014). InstallDir points at %ProgramFiles% by default.
InstallDir "$PROGRAMFILES64\${APP_NAME}"
InstallDirRegKey HKLM "Software\${APP_NAME}" "InstallDir"
RequestExecutionLevel admin

!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_DIRECTORY        ; <-- the user picks the install location
Page custom DbPageCreate DbPageLeave
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "PortugueseBR"
!insertmacro MUI_LANGUAGE "English"

Function DbPageCreate
    ; The installer runs elevated, but $APPDATA still belongs to the user that
    ; started it; the app will read the same pgpass file.
    StrCpy $DbUser "cursomusica"
    ReadEnvStr $0 "PGUSER"
    ${If} $0 != ""
        StrCpy $DbUser $0
    ${EndIf}

    ReadEnvStr $0 "PGPASSWORD"
    ${If} $0 != ""
        StrCpy $DbPassword $0
    ${EndIf}

    !insertmacro MUI_HEADER_TEXT "Banco de dados PostgreSQL" "Informe o usuário e a senha que o CursoMusica usará para acessar o banco."
    nsDialogs::Create 1018
    Pop $0
    ${If} $0 == error
        Abort
    ${EndIf}

    ${NSD_CreateLabel} 0 0 100% 30u "Servidor localhost:5432, banco curso-musica, schema curso-musica.$\r$\nO usuário precisa poder criar o schema e as tabelas."
    Pop $0

    ${NSD_CreateLabel} 0 38u 55u 12u "Usuário:"
    Pop $0
    ${NSD_CreateText} 60u 36u 190u 12u "$DbUser"
    Pop $DbUserField

    ${NSD_CreateLabel} 0 58u 55u 12u "Senha:"
    Pop $0
    ${NSD_CreateText} 60u 56u 190u 12u "$DbPassword"
    Pop $DbPasswordField
    ; EM_SETPASSWORDCHAR: the field is stored masked, not as plain text.
    System::Call 'user32::SendMessage(p $DbPasswordField, i 0x00CC, i 0x25CF, i 0)'

    ${NSD_CreateCheckbox} 0 80u 100% 12u "Salvar a senha no pgpass para o app abrir sem pedir novamente"
    Pop $DbSavePasswordCheck
    ${NSD_SetState} $DbSavePasswordCheck ${BST_CHECKED}

    nsDialogs::Show
FunctionEnd

Function DbPageLeave
    ${NSD_GetText} $DbUserField $DbUser
    ${NSD_GetText} $DbPasswordField $DbPassword
    ${NSD_GetState} $DbSavePasswordCheck $DbSavePassword

    ${If} $DbUser == ""
        MessageBox MB_ICONEXCLAMATION|MB_OK "Informe o usuário do PostgreSQL."
        Abort
    ${EndIf}

    ${If} $DbPassword == ""
        MessageBox MB_ICONEXCLAMATION|MB_OK "Informe a senha do PostgreSQL."
        Abort
    ${EndIf}

    ; Child PowerShell scripts and the migrator inherit these variables; the
    ; password is never written to a command line or to the logs.
    System::Call 'kernel32::SetEnvironmentVariable(t "PGHOST", t "localhost")'
    System::Call 'kernel32::SetEnvironmentVariable(t "PGPORT", t "5432")'
    System::Call 'kernel32::SetEnvironmentVariable(t "PGUSER", t "$DbUser")'
    System::Call 'kernel32::SetEnvironmentVariable(t "PGPASSWORD", t "$DbPassword")'
    System::Call 'kernel32::SetEnvironmentVariable(t "PGDATABASE", t "curso-musica")'
    System::Call 'kernel32::SetEnvironmentVariable(t "CURSOMUSICA_PG_SCHEMA", t "curso-musica")'
FunctionEnd

Section "CursoMusica" SecMain
    SectionIn RO
    SetOutPath "$INSTDIR"

    ; Application and runtime dependencies (JUCE app + bundled libraries from
    ; ADR 0002: FluidSynth, libsndfile, SoundFont/samples). Everything needed so
    ; the app is ready to use after install (REQ-014).
    File "${APPEXE}"
    File "${APPICON}"

    ; The migrator ships next to the app (and next to the installer file, see the
    ; release workflow): it moves an older CursoMusica.settings into the central
    ; database and can write the original file back byte for byte (ADR 0010).
    File "${MIGRATOREXE}"

    ; Bundled runtime (SoundFont/samples/DLLs) when the build produced it; the
    ; installer still succeeds when it did not (the build passes -DRUNTIME).
!ifdef RUNTIME
    ; Backslash wildcard on purpose: on Windows NSIS matches with FindFirstFile,
    ; which rejects a "/" separator ("no files found"). RUNTIMEDIR is absolute
    ; and native (see release.yml and build-installer.sh).
    File /r "${RUNTIMEDIR}\*.*"
!endif

    ; Remember the chosen directory for upgrades and uninstall.
    WriteRegStr HKLM "Software\${APP_NAME}" "InstallDir" "$INSTDIR"
    WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\${APP_NAME}" "DisplayName" "${APP_NAME}"
    WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\${APP_NAME}" "UninstallString" "$INSTDIR\uninstall.exe"

    WriteUninstaller "$INSTDIR\uninstall.exe"

    CreateDirectory "$SMPROGRAMS\${APP_NAME}"
    CreateShortCut "$SMPROGRAMS\${APP_NAME}\${APP_NAME}.lnk" "$INSTDIR\${APP_EXE}" "" "$INSTDIR\${APP_ICON}"
    CreateShortCut "$DESKTOP\${APP_NAME}.lnk" "$INSTDIR\${APP_EXE}" "" "$INSTDIR\${APP_ICON}"

    ; Verify the progress database: the "curso-musica" database on port 5432 and
    ; the "curso" schema (client, 2026-11-18). The check creates whichever is
    ; missing when the PostgreSQL user is allowed to. The database is optional
    ; (ADR 0006: the app runs local-only without it), so a failure only informs
    ; the student and writes the reason to %TEMP%\cursomusica-db-check.log — it
    ; never aborts the installation.
    File "${DBCHECKSCRIPT}"
    nsExec::ExecToStack 'powershell.exe -NoProfile -ExecutionPolicy Bypass -File "$INSTDIR\ensure-database.ps1"'
    Pop $0
    Pop $1
    DetailPrint "Verificacao do banco: $0"
    ${If} $0 != "0"
        MessageBox MB_ICONINFORMATION|MB_OK "Nao foi possivel confirmar o banco de progresso (curso-musica / schema curso-musica). O app avisa na abertura quando nao consegue conectar. Detalhes: %TEMP%\cursomusica-db-check.log"
    ${EndIf}

    ; Central storage (ADR 0010): the installed app reads and writes accounts,
    ; progress and preferences in PostgreSQL. This writes the only local file
    ; left — the bootstrap with the server address — and, when an older
    ; CursoMusica.settings exists, runs the migrator so nothing is lost.
    File "${CONFIGSCRIPT}"
    nsExec::ExecToStack 'powershell.exe -NoProfile -ExecutionPolicy Bypass -File "$INSTDIR\configure-storage.ps1" -InstallDir "$INSTDIR" -Migrate'
    Pop $0
    Pop $1
    DetailPrint "Armazenamento central: $0"
    ${If} $0 == "2"
        MessageBox MB_ICONINFORMATION|MB_OK "O banco foi configurado, mas a migracao dos dados antigos nao terminou. O arquivo CursoMusica.settings continua intacto em %APPDATA%\CursoMusica. Detalhes: %TEMP%\cursomusica-storage.log"
    ${ElseIf} $0 != "0"
        MessageBox MB_ICONINFORMATION|MB_OK "Nao foi possivel gravar a configuracao do banco. Abra Configuracoes -> Banco de dados no app. Detalhes: %TEMP%\cursomusica-storage.log"
    ${EndIf}

    ; The app never stores the password itself; when the user asks, write the
    ; standard libpq pgpass so a shortcut launched from the Start menu can
    ; authenticate without an environment variable.
    ${If} $DbSavePassword == ${BST_CHECKED}
        CreateDirectory "$APPDATA\postgresql"
        FileOpen $0 "$APPDATA\postgresql\pgpass.conf" w
        FileWrite $0 "localhost:5432:*:$DbUser:$DbPassword$\r$\n"
        FileClose $0
    ${EndIf}
SectionEnd

Section "Uninstall"
    Delete "$INSTDIR\${APP_EXE}"
    Delete "$INSTDIR\${APP_ICON}"
    Delete "$INSTDIR\ensure-database.ps1"
    Delete "$INSTDIR\configure-storage.ps1"
    Delete "$INSTDIR\CursoMusicaMigrator.exe"
    Delete "$INSTDIR\uninstall.exe"
    RMDir /r "$INSTDIR"
    Delete "$SMPROGRAMS\${APP_NAME}\${APP_NAME}.lnk"
    RMDir "$SMPROGRAMS\${APP_NAME}"
    Delete "$DESKTOP\${APP_NAME}.lnk"
    DeleteRegKey HKLM "Software\${APP_NAME}"
    DeleteRegKey HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\${APP_NAME}"
SectionEnd
