# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

话术粘贴工具 (Huashu Paste Tool) - A Windows MFC dialog application that allows users to input text and paste it anywhere by pressing the middle mouse button.

## Build Commands

Open `Huashu.sln` in Visual Studio 2022 and build using:
- **Debug**: Ctrl+Shift+B or Build > Build Solution
- **Release**: Change configuration to Release, then build

Command line build (requires VS2022 Developer Command Prompt):
```
msbuild Huashu.sln /p:Configuration=Release /p:Platform=x64
```

## Architecture

### Core Components

- **CHuashuApp** (`HuashuApp.h/cpp`): MFC application class, initializes the main dialog
- **CHuashuDlg** (`HuashuDlg.h/cpp`): Main dialog with input field and mouse hook functionality
  - Uses `WH_MOUSE_LL` low-level mouse hook to capture middle button clicks globally
  - Copies text to clipboard and simulates Ctrl+V paste on middle click

### Key Implementation Details

- Low-level mouse hook (`LowLevelMouseProc`) runs globally and captures `WM_MBUTTONDOWN`
- Text synchronization: Edit control changes update static `s_strHuashu` via `OnEnChangeEditHuashu`
- Paste simulation uses `SendInput` API with 4 keyboard events (Ctrl down, V down, V up, Ctrl up)

### File Structure

```
├── Huashu.sln              # VS solution file
├── Huashu.vcxproj          # VS project file
├── HuashuApp.h/cpp         # Application class
├── HuashuDlg.h/cpp         # Dialog class with mouse hook
├── resource.h              # Resource IDs
├── Huashu.rc               # Dialog and control definitions
├── stdafx.h/cpp            # Precompiled header
└── res/Huashu.rc2          # Non-editable resources
```

## MFC Conventions

- Uses Unicode character set
- Dynamic MFC linking
- Precompiled headers via `stdafx.h`
- Dialog-based application (no document/view architecture)
