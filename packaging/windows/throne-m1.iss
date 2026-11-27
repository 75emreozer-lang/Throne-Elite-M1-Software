[Setup]
AppName=Throne Elite M1 Control Center
AppVersion=1.0.0
AppPublisher=Throne
DefaultDirName={autopf}\Throne Elite M1
DefaultGroupName=Throne Elite M1
OutputDir=..\..\dist
OutputBaseFilename=ThroneEliteM1-Setup
Compression=lzma2
SolidCompression=yes
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
WizardStyle=modern
UninstallDisplayIcon={app}\throne-m1.exe

[Files]
Source: "..\..\dist\ThroneEliteM1\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{group}\Throne Elite M1"; Filename: "{app}\throne-m1.exe"
Name: "{autodesktop}\Throne Elite M1"; Filename: "{app}\throne-m1.exe"

[Run]
Filename: "{app}\throne-m1.exe"; Description: "Launch Throne Elite M1"; Flags: nowait postinstall skipifsilent
