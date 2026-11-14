; Copyright (C) 2026 Gianluigi Tiesi <sherpya@gmail.com>
; SPDX-License-Identifier: GPL-3.0-or-later

; CMake/MinGW x86 distribution for Windows XP and Pentium MMX.
; Inno Setup 5.6.1 Unicode is the last release supporting Windows XP.
; https://jrsoftware.org/isdl-old.php
#if VER != EncodeVer(5,6,1)
  #error This XP installer requires Inno Setup 5.6.1 Unicode.
#endif
#ifndef PH_BUILD_DIR
  #error Define PH_BUILD_DIR as the CMake bin directory.
#endif
#ifndef PH_SOURCE_DIR
  #define PH_SOURCE_DIR "..\.."
#endif
#define AppVersion GetFileVersion(PH_BUILD_DIR + "\ProcessHacker.exe")

[Setup]
AppId=Process_Hacker2_PentiumMMX
AppName=Process Hacker
AppVersion={#AppVersion}
AppVerName=Process Hacker 2.39
AppPublisher=Process Hacker Team
DefaultDirName={pf}\Process Hacker 2
DefaultGroupName=Process Hacker 2
MinVersion=5.1
ArchitecturesAllowed=x86
PrivilegesRequired=admin
LicenseFile={#PH_SOURCE_DIR}\LICENSE.txt
SetupIconFile={#PH_SOURCE_DIR}\ProcessHacker\ProcessHacker.ico
UninstallDisplayIcon={app}\ProcessHacker.exe
OutputBaseFilename=processhacker-2.39-pentium-mmx-setup
; Keep decompression memory low on older machines.
Compression=zip/9
SolidCompression=no
AppMutex=Global\ProcessHacker2Mutant

[Languages]
Name: en; MessagesFile: compiler:Default.isl
Name: it; MessagesFile: compiler:Languages\Italian.isl

[Tasks]
Name: desktopicon; Description: {cm:CreateDesktopIcon}; Flags: unchecked

[Files]
Source: {#PH_BUILD_DIR}\ProcessHacker.exe; DestDir: {app}; Flags: ignoreversion
Source: {#PH_SOURCE_DIR}\LICENSE.txt; DestDir: {app}; Flags: ignoreversion
Source: {#PH_SOURCE_DIR}\COPYRIGHT.txt; DestDir: {app}; Flags: ignoreversion
Source: {#PH_SOURCE_DIR}\THIRD-PARTY-NOTICES.txt; DestDir: {app}; Flags: ignoreversion
Source: {#PH_SOURCE_DIR}\README.md; DestDir: {app}; Flags: ignoreversion
Source: {#PH_SOURCE_DIR}\README.original.md; DestDir: {app}; Flags: ignoreversion
Source: {#PH_SOURCE_DIR}\HACKING.md; DestDir: {app}; Flags: ignoreversion
Source: {#PH_SOURCE_DIR}\RELEASING.md; DestDir: {app}; Flags: ignoreversion
Source: {#PH_BUILD_DIR}\plugins\*.dll; DestDir: {app}\plugins; Flags: ignoreversion skipifsourcedoesntexist

[Icons]
Name: {group}\Process Hacker; Filename: {app}\ProcessHacker.exe
Name: {commondesktop}\Process Hacker; Filename: {app}\ProcessHacker.exe; Tasks: desktopicon

[Run]
Filename: {app}\ProcessHacker.exe; Description: {cm:LaunchProgram,Process Hacker}; Flags: nowait postinstall skipifsilent
