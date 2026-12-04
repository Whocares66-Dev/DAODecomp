# DAODecomp

A byte-accurate C++ decompilation of **Dragon Age: Origins** (`DAOrigins.exe`, GOG `1.05.13263.0`, compiled with Visual C++ 2005 SP1).

## Purpose

DAODecomp aims to reconstruct clean, readable, whole-program-linkable C++ source code for *Dragon Age: Origins* using real engine types, canonical shared headers, VC8 STL, and official SDK headers (Direct3D 9, PhysX 2.8.1, FMOD Ex). Every decompiled engine function is compiled with the original Visual C++ 2005 SP1 toolchain and verified against `DAOrigins.exe` so the resulting translation units link cleanly into a working Windows executable.

- **Headers (`include/`):** Canonical shared class and engine headers.
- **Source (`src/`):** Consolidated C++ translation units organized by subsystem (~24,800+ matched functions across ~2,412 units).
- **Documentation (`docs/`):** Toolchain, compiler codegen, linking, layout, data, PE image, and engineering documentation.

## Building

Building requires Windows, the original **Visual C++ 2005 SP1** toolchain (`cl` 14.00.50727.762), the matching third-party SDKs (DirectX SDK Nov 2007, NVIDIA PhysX 2.8.1, FMOD Ex 4.24.16, Windows SDKs), Python 3.11+, and **your own legally obtained copy** of `DAOrigins.exe` (GOG `1.05.13263.0`).

At a high level, from PowerShell at the repository root:

```powershell
# 1. Build all plain translation units and run the whole-program verification link
python tools/link/build_objs.py --set plain --jobs 8
python tools/link/measure_link.py plain --jobs 8

# 2. Extract build measurements against your own DAOrigins.exe and build a custom executable
python tools/custom_exe.py extract --image <path-to-your-DAOrigins.exe> --jobs 8
python tools/custom_exe.py build --jobs 8
```

See **[BUILD.md](BUILD.md)** for complete step-by-step toolchain setup, third-party library build instructions, quality gates, and instructions for running the custom executable, and **[docs/toolchain.md](docs/toolchain.md)** for exact compiler and SDK details.

## Legal Disclaimer

- **No copyrighted game data is included.** This repository contains **no** game assets, **no** game binaries (`DAOrigins.exe`), **no** proprietary third-party SDK redistributables, and **no** copyrighted DLC encryption keys. Any runtime key bytes or un-decompiled fallback ranges required to assemble a local playable executable are extracted locally on your machine from your own copy of `DAOrigins.exe` into the git-ignored `build/` directory and must never be distributed.
- **Legally owned copy required.** Building or running the executable requires a legitimate copy of *Dragon Age: Origins* (GOG `1.05.13263.0`).
- **No affiliation.** This is an independent community preservation and research project. It is not affiliated with, endorsed by, or sponsored by BioWare or Electronic Arts. *Dragon Age* and all related marks, names, and assets are the property of their respective owners.

## License

This project is licensed under the **GNU General Public License v3.0** — see **[LICENSE](LICENSE)** for details.
