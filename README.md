# Net Speed Monitor

[![License](https://img.shields.io/badge/license-MIT-e5484d)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-Windows%2010%2F11%20x64-23252a)](#requirements)

**English** · [Português (Brasil)](README.pt-BR.md)

**Net Speed Monitor** is a free, open-source Windows utility that shows real-time network speed in an overlay and in the system tray.

## Features

- Real-time network speed overlay.
- System tray icon with controls.
- Enable/disable monitoring.
- Auto-start with Windows option.

## Requirements

- Windows 10/11 x64.
- CMake 3.16+ and MSVC (Visual Studio 2022) for building.

## Build

```bat
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

Output: `build\bin\Release\NetSpeedMonitor.exe`

Or run `build-release.ps1`.

## Usage

Launch `NetSpeedMonitor.exe`. An icon appears in the system tray and the overlay in the bottom-left corner.

Tray menu:
- Mostrar/Ocultar Overlay
- Iniciar/Parar Monitoramento
- Configuracoes
- Sair

Double-click tray icon toggles overlay visibility.

## Project structure

```
src\            C++ source
resources\      icons and rc
```

## License

[MIT](LICENSE) © Fand-labs

---

Part of **[Fand-labs](https://github.com/Fand-labs)**.
