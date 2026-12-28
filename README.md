# Common Frontend UI

> Modular **Unreal Engine 5.8+** frontend UI framework built on Epic's **CommonUI** and **Enhanced Input** with activatable widget stacks, a data-driven Settings Registry, key remapping, modal dialogues, and a dedicated Slate loading screen module.

[![UE 5.8+](https://img.shields.io/badge/Unreal%20Engine-5.8%2B-black.svg?logo=unrealengine)](https://www.unrealengine.com)
[![Tests: 8/8 Passing](https://img.shields.io/badge/Tests-8%2F8%20Passing-success.svg)](RELEASE_NOTES.md)
[![License: MIT](https://img.shields.io/badge/License-MIT-gold.svg)](LICENSE)

![CommonFrontendUI Banner](Resources/social-preview.png)

## Highlights
- **Activatable Widget Stacks**: Clean layered UI management powered by CommonUI.
- **Settings Registry (`UCommonFrontendSettingsRegistry`)**: Data-driven video, audio, gameplay, and input settings supporting auto-save, buffered (non-auto-save), and hybrid per-tab modes.
- **Key Remapping & Modals**: Keyboard/gamepad remapping and reusable async modal choice dialogues with optional `AssociatedTag`.
- **Loading Screen Module**: Dedicated `CommonFrontendUI_LoadingScreen` Slate module with null-viewport safety.
- **Verified on UE 5.8.4**: `8/8` headless automation tests passing (`0` warnings, `0` errors) — `3.37 ms` for 10,000 lambda helper round-trips, `14.72 ms` for 1,000 × 20 hybrid tab scans.

## How It Works

```mermaid
flowchart LR
    Cfg["UCommonFrontendUI_DataConfig"] --> Sub["UCommonFrontendUI_Subsystem"]
    Sub --> Layout["UCommonPrimaryLayoutWidget (CommonUI Stacks)"]
    Reg["UCommonFrontendSettingsRegistry"] --> Mode["Auto-Save / Buffered / Hybrid Per-Tab"]
    Load["CommonFrontendUI_LoadingScreen"] --> Slate["Threaded Slate Loading Overlay"]
```

## Quick Install
1. Download the [latest release](https://github.com/1SHAMAY1/Plugin-CommonFrontendUI/releases/latest) or clone into `Plugins/CommonFrontendUI/`.
2. Enable **CommonFrontendUI** (and Epic's **CommonUI** + **Enhanced Input**) under **Edit > Plugins**.

## Documentation
| Guide | Description |
| :--- | :--- |
| [docs/USER_GUIDE.md](docs/USER_GUIDE.md) | Full setup, widget layers, settings registry, and loading screen guide |
| [docs/API_REFERENCE.md](docs/API_REFERENCE.md) | Full C++ & Blueprint API reference (signatures, access & purpose) |
| [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) | Module split, subsystems, and CommonUI stack design |
| [RELEASE_NOTES.md](RELEASE_NOTES.md) | UE 5.8.4 bug fixes, verification report, and performance profile |
| [CHANGELOG.md](CHANGELOG.md) | Version history |
| [CONTRIBUTING.md](CONTRIBUTING.md) | How to contribute, code style, and PR checklist |
| [SECURITY.md](SECURITY.md) | Private vulnerability reporting |

---
Part of the [**Unreal Essential Suite**](https://github.com/1SHAMAY1/Unreal-Essential-Suite) · [MIT License](LICENSE) · [Shankharaj Datta](https://www.linkedin.com/in/shankharaj-datta-45921a28a/)
