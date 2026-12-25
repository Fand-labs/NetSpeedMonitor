# Net Speed Monitor

[![Release](https://img.shields.io/github/v/release/Fand-labs/NetSpeedMonitor?color=e5484d)](https://github.com/Fand-labs/NetSpeedMonitor/releases)
[![License](https://img.shields.io/badge/license-MIT-e5484d)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-Windows%2010%2F11%20x64-242426)](#requisitos)
[![C++](https://img.shields.io/badge/C%2B%2B-CMake-242426)](#compilar-do-código-fonte)

[English](README.md) · **Português (Brasil)**

<p align="center">
  <img src="assets/social-preview.png" alt="Net Speed Monitor — overlay de velocidade de rede em tempo real para Windows" width="800">
</p>

**O Net Speed Monitor é um utilitário gratuito e open source para Windows** que mostra a
velocidade de rede em tempo real em um overlay e na bandeja do sistema.

Página do projeto: **https://fand-labs.github.io/pt-BR/#netspeedmonitor**

## Funcionalidades

- **Overlay de velocidade de rede em tempo real** no canto inferior esquerdo da tela.
- **Ícone na bandeja do sistema** com controles: mostrar/ocultar overlay, iniciar/parar
  monitoramento, configurações e sair.
- **Seleção de interface de rede** nas configurações.
- **Opção de iniciar com o Windows**.
- **Duplo clique no ícone da bandeja** alterna a visibilidade do overlay.

## Requisitos

- Windows 10/11 x64.
- CMake 3.16+ e MSVC (Visual Studio 2022) para compilar.

## Download

Pacote na página de [Releases](https://github.com/Fand-labs/NetSpeedMonitor/releases):

- **Portátil**: baixe `NetSpeedMonitor.exe`, coloque em qualquer pasta e execute.

Link direto da versão atual (1.0.0):

| Arquivo | Download | SHA-256 |
|---|---|---|
| NetSpeedMonitor.exe | [baixar](https://github.com/Fand-labs/NetSpeedMonitor/releases/download/v1.0.0/NetSpeedMonitor.exe) | `9c36597ba4fef0568eeeaf5a3a48309de208bab88feaaa5eeec775dc7a820536` |

Confira antes de executar:

```powershell
Get-FileHash .\NetSpeedMonitor.exe -Algorithm SHA256
```

O executável **ainda não tem assinatura de código**, então o SmartScreen do Windows pode mostrar
um aviso. Versões anteriores continuam nas tags de release.

## Uso

Execute `NetSpeedMonitor.exe`. Um ícone aparece na bandeja do sistema e o overlay no canto
inferior esquerdo.

Menu da bandeja:

- Mostrar/Ocultar Overlay
- Iniciar/Parar Monitoramento
- Configuracoes
- Sair

Duplo clique no ícone da bandeja alterna a visibilidade do overlay.

## Compilar do código-fonte

```bat
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

Saída: `build\bin\Release\NetSpeedMonitor.exe`. Ou rode `build-release.ps1`.

### Ícone

O ícone canônico é `src\resources\netspeed.svg`. `src\resources\netspeed.ico` traz os tamanhos
usados pelo executável e pela bandeja.

## Estrutura do projeto

```
NetSpeedMonitor\
├── src\                código C++
│   └── resources\      netspeed.svg, netspeed.ico e app.rc
├── assets\             capa social
├── CMakeLists.txt
└── build-release.ps1
```

## Contribuindo

Ideias, bug reports e PRs são bem-vindos: veja [CONTRIBUTING.md](CONTRIBUTING.md) e
[SECURITY.md](SECURITY.md) para reportar vulnerabilidades. Veja [CHANGELOG.md](CHANGELOG.md) para
o histórico de versões.

## Licença

[MIT](LICENSE) © Fand-labs

---

Parte da **[Fand-labs](https://github.com/Fand-labs)** — laboratório independente de software open
source que cria aplicativos desktop práticos, utilitários para Windows, ferramentas de
monitoramento de hardware e recursos para desenvolvedores. Hub dos projetos:
[fand-labs.github.io/pt-BR](https://fand-labs.github.io/pt-BR/). Outros projetos:
[RedCore](https://github.com/Fand-labs/RedCore),
[VeloCopy](https://github.com/Fand-labs/VeloCopy) e
[PowerControl](https://github.com/Fand-labs/PowerControl).
