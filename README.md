# Net Speed Monitor

[![Release](https://img.shields.io/github/v/release/Fand-labs/NetSpeedMonitor?color=e5484d)](https://github.com/Fand-labs/NetSpeedMonitor/releases)
[![License](https://img.shields.io/badge/license-MIT-e5484d)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-Windows%2010%2F11%20x64-242426)](#requirements)
[![C++](https://img.shields.io/badge/C%2B%2B-CMake-242426)](#build-from-source)

**English** · [Português (Brasil)](README.pt-BR.md)

<p align="center">
  <img src="assets/social-preview.png" alt="Net Speed Monitor — real-time network speed overlay for Windows" width="800">
</p>

**Net Speed Monitor is a free, open-source Windows utility** that shows real-time network speed
in an overlay and in the system tray.

Project page: **https://fand-labs.github.io/#netspeedmonitor**

## Features

- **Real-time network speed overlay** in the bottom-left corner of the screen.
- **System tray icon** with controls: show/hide overlay, start/stop monitoring, settings and exit.
- **Network interface selection** in the settings.
- **Auto-start with Windows** option.
- **Double-click the tray icon** toggles the overlay visibility.

## Requirements

- Windows 10/11 x64.
- CMake 3.16+ and MSVC (Visual Studio 2022) to build.

## Download

Package on the [Releases](https://github.com/Fand-labs/NetSpeedMonitor/releases) page:

- **Portable**: download `NetSpeedMonitor.exe`, put it in any folder and run it.

Direct link for the current version (1.0.0):

| File | Download | SHA-256 |
|---|---|---|
| NetSpeedMonitor.exe | [download](https://github.com/Fand-labs/NetSpeedMonitor/releases/download/v1.0.0/NetSpeedMonitor.exe) | `9c36597ba4fef0568eeeaf5a3a48309de208bab88feaaa5eeec775dc7a820536` |

Verify before running:

```powershell
Get-FileHash .\NetSpeedMonitor.exe -Algorithm SHA256
```

The executable is **not code-signed** yet, so Windows SmartScreen may show a warning. Earlier
versions remain on their release tags.

## Usage

Launch `NetSpeedMonitor.exe`. An icon appears in the system tray and the overlay in the
bottom-left corner.

Tray menu:

- Mostrar/Ocultar Overlay
- Iniciar/Parar Monitoramento
- Configuracoes
- Sair

Double-click the tray icon to toggle overlay visibility.

## Build from source

```bat
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

Output: `build\bin\Release\NetSpeedMonitor.exe`. Or run `build-release.ps1`.

### Icon

The canonical icon is `src\resources\netspeed.svg`. `src\resources\netspeed.ico` holds the sizes
used by the executable and the tray.

## Project structure

```
NetSpeedMonitor\
├── src\                C++ source
│   └── resources\      netspeed.svg, netspeed.ico and app.rc
├── assets\             social preview
├── CMakeLists.txt
└── build-release.ps1
```

## Contributing

Ideas, bug reports and PRs are welcome: see [CONTRIBUTING.md](CONTRIBUTING.md) and
[SECURITY.md](SECURITY.md) for vulnerability reports. See [CHANGELOG.md](CHANGELOG.md) for the
version history.

## License

[MIT](LICENSE) © Fand-labs

---

Part of **[Fand-labs](https://github.com/Fand-labs)** — an independent open-source software lab
building practical desktop applications, Windows utilities, hardware monitoring tools and
developer resources. Project hub: [fand-labs.github.io](https://fand-labs.github.io/). More
projects: [RedCore](https://github.com/Fand-labs/RedCore),
[VeloCopy](https://github.com/Fand-labs/VeloCopy) and
[PowerControl](https://github.com/Fand-labs/PowerControl).
