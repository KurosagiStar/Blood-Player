Unicode true
SetCompressor /SOLID lzma
RequestExecutionLevel user
ManifestDPIAware true

!include "MUI2.nsh"
!include "FileFunc.nsh"

!define APP_NAME "Bloody Player"
!define APP_VERSION "0.2.0"
!define APP_KEY "Software\BloodyPlayer"
!define UNINSTALL_KEY "Software\Microsoft\Windows\CurrentVersion\Uninstall\BloodyPlayer"

Name "${APP_NAME}"
OutFile "..\target\installer\BloodyPlayer-${APP_VERSION}-windows-x64-setup.exe"
InstallDir "$LOCALAPPDATA\Programs\BloodyPlayer"
InstallDirRegKey HKCU "${APP_KEY}" "InstallDir"
BrandingText "${APP_NAME} ${APP_VERSION}"

VIProductVersion "0.2.0.0"
VIAddVersionKey "ProductName" "${APP_NAME}"
VIAddVersionKey "ProductVersion" "${APP_VERSION}"
VIAddVersionKey "FileDescription" "Bloody Player Installer"
VIAddVersionKey "FileVersion" "0.2.0.0"
VIAddVersionKey "LegalCopyright" "GPL-3.0-or-later"

!define MUI_ICON "..\assets\blood-player.ico"
!define MUI_UNICON "..\assets\blood-player.ico"
!define MUI_FINISHPAGE_RUN "$INSTDIR\BloodyPlayer.exe"

!insertmacro MUI_PAGE_COMPONENTS
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH

!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES

!insertmacro MUI_LANGUAGE "Spanish"
!insertmacro MUI_LANGUAGE "English"

!macro NotifyShell
    System::Call 'shell32::SHChangeNotify(i 0x08000000, i 0, p 0, p 0)'
!macroend

!macro RegExt Ext Desc
    WriteRegStr HKCU "Software\Classes\BloodyPlayer.Media" "" "Bloody Player Media"
    WriteRegStr HKCU "Software\Classes\BloodyPlayer.Media\DefaultIcon" "" "$INSTDIR\BloodyPlayer.exe,0"
    WriteRegStr HKCU "Software\Classes\BloodyPlayer.Media\shell\open\command" "" '"$INSTDIR\BloodyPlayer.exe" "%1"'
    WriteRegStr HKCU "${APP_KEY}\Capabilities\FileAssociations" "${Ext}" "BloodyPlayer.Media"
    WriteRegStr HKCU "Software\Classes\${Ext}\OpenWithProgids" "BloodyPlayer.Media" ""
!macroend

!macro UnregExt Ext
    DeleteRegValue HKCU "Software\Classes\${Ext}\OpenWithProgids" "BloodyPlayer.Media"
!macroend

Section "Bloody Player" SecMain
    SectionIn RO
    IfSilent 0 +2
        Sleep 500
    SetOutPath "$INSTDIR"
    File "..\target\BloodyPlayer.exe"
    File "..\vendor\libmpv\libmpv-2.dll"
    WriteUninstaller "$INSTDIR\uninstall.exe"
    CreateShortcut "$SMPROGRAMS\Bloody Player.lnk" "$INSTDIR\BloodyPlayer.exe"

    WriteRegStr HKCU "${APP_KEY}" "InstallDir" "$INSTDIR"
    WriteRegStr HKCU "${UNINSTALL_KEY}" "DisplayName" "${APP_NAME}"
    WriteRegStr HKCU "${UNINSTALL_KEY}" "DisplayVersion" "${APP_VERSION}"
    WriteRegStr HKCU "${UNINSTALL_KEY}" "Publisher" "KurosagiStar"
    WriteRegStr HKCU "${UNINSTALL_KEY}" "DisplayIcon" "$INSTDIR\BloodyPlayer.exe,0"
    WriteRegStr HKCU "${UNINSTALL_KEY}" "InstallLocation" "$INSTDIR"
    WriteRegStr HKCU "${UNINSTALL_KEY}" "UninstallString" '"$INSTDIR\uninstall.exe"'
    WriteRegStr HKCU "${UNINSTALL_KEY}" "QuietUninstallString" '"$INSTDIR\uninstall.exe" /S'
    WriteRegDWORD HKCU "${UNINSTALL_KEY}" "NoModify" 1
    WriteRegDWORD HKCU "${UNINSTALL_KEY}" "NoRepair" 1
    ${GetSize} "$INSTDIR" "/S=0K" $0 $1 $2
    WriteRegDWORD HKCU "${UNINSTALL_KEY}" "EstimatedSize" $0
SectionEnd

Section "Asociar archivos de video y audio" SecAssoc
    WriteRegStr HKCU "${APP_KEY}\Capabilities" "ApplicationName" "${APP_NAME}"
    WriteRegStr HKCU "${APP_KEY}\Capabilities" "ApplicationDescription" "Minimalist native video player written in Blood"
    WriteRegStr HKCU "${APP_KEY}\Capabilities" "ApplicationIcon" "$INSTDIR\BloodyPlayer.exe,0"
    WriteRegStr HKCU "Software\Classes\Applications\BloodyPlayer.exe" "FriendlyAppName" "${APP_NAME}"
    WriteRegStr HKCU "Software\Classes\Applications\BloodyPlayer.exe\DefaultIcon" "" "$INSTDIR\BloodyPlayer.exe,0"
    WriteRegStr HKCU "Software\Classes\Applications\BloodyPlayer.exe\shell\open\command" "" '"$INSTDIR\BloodyPlayer.exe" "%1"'

    !insertmacro RegExt ".mp4" "MP4 Video"
    !insertmacro RegExt ".mkv" "MKV Video"
    !insertmacro RegExt ".avi" "AVI Video"
    !insertmacro RegExt ".webm" "WebM Video"
    !insertmacro RegExt ".mov" "QuickTime Video"
    !insertmacro RegExt ".wmv" "WMV Video"
    !insertmacro RegExt ".flv" "Flash Video"
    !insertmacro RegExt ".m4v" "M4V Video"
    !insertmacro RegExt ".ts" "Transport Stream"
    !insertmacro RegExt ".mpg" "MPEG Video"
    !insertmacro RegExt ".mpeg" "MPEG Video"
    !insertmacro RegExt ".mp3" "MP3 Audio"
    !insertmacro RegExt ".flac" "FLAC Audio"
    !insertmacro RegExt ".wav" "WAV Audio"
    !insertmacro RegExt ".ogg" "OGG Audio"
    !insertmacro RegExt ".opus" "Opus Audio"
    !insertmacro RegExt ".m4a" "M4A Audio"
    !insertmacro RegExt ".aac" "AAC Audio"

    WriteRegStr HKCU "Software\RegisteredApplications" "BloodyPlayer" "${APP_KEY}\Capabilities"
    !insertmacro NotifyShell
SectionEnd

Section /o "Acceso directo en el Escritorio" SecDesktop
    CreateShortcut "$DESKTOP\Bloody Player.lnk" "$INSTDIR\BloodyPlayer.exe"
SectionEnd

Function .onInstSuccess
    IfSilent 0 +2
        Exec '"$INSTDIR\BloodyPlayer.exe"'
FunctionEnd

Section "Uninstall"
    Delete "$INSTDIR\BloodyPlayer.exe"
    Delete "$INSTDIR\libmpv-2.dll"
    Delete "$INSTDIR\uninstall.exe"
    RMDir "$INSTDIR"
    Delete "$SMPROGRAMS\Bloody Player.lnk"
    Delete "$DESKTOP\Bloody Player.lnk"

    !insertmacro UnregExt ".mp4"
    !insertmacro UnregExt ".mkv"
    !insertmacro UnregExt ".avi"
    !insertmacro UnregExt ".webm"
    !insertmacro UnregExt ".mov"
    !insertmacro UnregExt ".wmv"
    !insertmacro UnregExt ".flv"
    !insertmacro UnregExt ".m4v"
    !insertmacro UnregExt ".ts"
    !insertmacro UnregExt ".mpg"
    !insertmacro UnregExt ".mpeg"
    !insertmacro UnregExt ".mp3"
    !insertmacro UnregExt ".flac"
    !insertmacro UnregExt ".wav"
    !insertmacro UnregExt ".ogg"
    !insertmacro UnregExt ".opus"
    !insertmacro UnregExt ".m4a"
    !insertmacro UnregExt ".aac"

    DeleteRegValue HKCU "Software\RegisteredApplications" "BloodyPlayer"
    DeleteRegKey HKCU "Software\Classes\BloodyPlayer.Media"
    DeleteRegKey HKCU "Software\Classes\Applications\BloodyPlayer.exe"
    DeleteRegKey HKCU "${APP_KEY}"
    DeleteRegKey HKCU "${UNINSTALL_KEY}"
    !insertmacro NotifyShell
SectionEnd
