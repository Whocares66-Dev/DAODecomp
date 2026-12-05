# Audit of All Missing 16-Byte `.text$yc` Scalar Runtime Initializers

**Baseline audited:** GOG `DAOrigins.exe` (`1.05.13263.0`, `716` `.text$yc` VAs in `0x00ACE0C0..0x00AD5190`) vs Wave 13 pure-MSVC link (`C:\project\DAODecomp-addr-parity\build\pure-exe\DAOrigins.{exe,map}`, `656` `.text$yc` VAs).

---

## 1. Closed-Form Reconciliation Against `dev/final-12kb-text-audit.md` §4.1

| 16-byte `.text$yc` pattern | GOG | Pure (W13) | Net Delta | 1-to-1 Matched | Pure Extra | Truly Missing in GOG | Restored in W16-P2 | Restored in W18 | Remaining |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| `fld dword [src]; fstp dword [dst]; ret` (`float`) | `45` | `15` | `-30` | `13` | `+2` *(deduplicated in W18)* | **`32`** | **`15`** | **`17`** | **`0`** |
| `fld qword [src]; fstp qword [dst]; ret` (`double`) | `30` | `2` | `-28` | `2` | `0` | **`28`** | **`15`** | **`13`** | **`0`** |
| `mov eax, [src]; mov [dst], eax; ret` (`int`) | `10` | `6` | `-4` | `6` | `0` | **`4`** | **`4`** | **`0`** | **`0`** |
| **Scalar Subtotal (`float` + `double` + `int`)** | **`85`** | **`23`** | **`-62`** | **`21`** | **`+2` → `0`** | **`64`** | **`34`** | **`30`** | **`0`** |
| `movzx eax, byte [src]; mov [dst], eax; ret` (`byte_zext`) | `1` | `0` | `-1` | `0` | `0` | **`1`** | **`1`** | **`0`** | **`0`** |
| `xor eax, eax; mov [dst], eax; ...; ret` (`zero_init`) | `3` | `2` | `-1` | `2` | `0` | **`1`** | **`0`** | **`1`** (`src/Rendering/`) | **`0`** |
| **All Missing 16-Byte Data Initializers** | **`89`** | **`25`** | **`-64`** | **`23`** | **`+2` → `0`** | **`66`** | **`35`** | **`31`** | **`0`** |

Additional fix landed in W16-P2:
- **`0x00ACE0F0`** (`id=58096`, `src/App/EclipseGame_Main.cpp`, `DAT_00c1d0a8`): was previously initialized with `HUGE_VAL` (loading CRT `__HUGE`), whereas GOG loads `__Inf` (`0x00C15040`, `std::numeric_limits<double>::infinity()`). Switched to `std::numeric_limits<double>::infinity()` and annotated both `0x00ACE0E0` (`EclipseGame::s_infinity`) and `0x00ACE0F0` (`DAT_00c1d0a8`).

---

## 2. Forensic Root Causes

1. **28 missing `(float, double)` infinity pairs (`56` inits) + 4 standalone `float` infinity inits (`60` total):**
   - Every single one loads `0x00C14FC8` (`_FInf`, `0x7F800000`, `std::numeric_limits<float>::infinity()`) and/or `0x00C15040` (`_Inf`, `0x7FF0000000000000`, `std::numeric_limits<double>::infinity()`) into a file-scope `.bss` scalar.
   - In VC8, `std::numeric_limits<T>::infinity()` is a non-constant-expression call returning `_FInf` / `_Inf`, so any TU that sees a header-level `static const float ... = std::numeric_limits<float>::infinity();` / `static const double ... = std::numeric_limits<double>::infinity();` emits a non-eliminable 16-byte `.text$yc` pair in exact `(float, double)` order even when neither constant is referenced in `.text` (29 of 30 pair TUs have 0 `.text` references; only `EclipseGame_Main.cpp` reads the `float` slot `0x00C1D190` = `EclipseGame::s_infinity`).
   - Restoring them with `static float DAT_<va> = std::numeric_limits<float>::infinity();` (`.bss$inf1`) and `static double DAT_<va> = std::numeric_limits<double>::infinity();` (`.bss$inf2`) reuses the existing `.bss$inf1` / `.bss$inf2` subsections from `src/Game/CCPlaceable.cpp`, keeps internal linkage, and matches GOG byte-for-byte under `daocheck.py`.
2. **4 missing Network `int` initializers (`0x00AD47D0..0x00AD4800`):**
   - `src/Network/CNetLayer.cpp` initialized `g_udpNetworkHandle` (`0x00C4BE88`) and 3 adjacent `int` globals (`0x00C4BE8C`, `0x00C4BE90`, `0x00C4BE94`) from `extern const int` `.rdata` constants (`0x00B58E00 = 1`, `0x00B58E04 = 8`, `0x00B58E30 = 0`, `0x00B58E34 = 1`). Previously `g_udpNetworkHandle` was defined as `int g_udpNetworkHandle = 0;` in `src/Network/CNetLayerInternal.cpp` (wrong value `0` instead of `1` and wrong TU). All 4 are restored in `src/Network/CNetLayer.cpp` + `src/Network/NetLayerConstants.cpp`.
3. **1 missing `movzx` byte-to-int initializer (`0x00AD01C0`):**
   - `src/App/CClientExoApp.cpp` initialized `DAT_00c327f0` (`0x00C327F0`, immediately between `g_clientExoApp` and `CClientExoApp::s_objectsRoot`) from `extern const unsigned char DAT_00B588D6 = 16` (`0x00B588D6`, in the `NetLayerConstants.cpp` `.rdata` block). Restored in `src/App/CClientExoApp.cpp` + `src/Network/NetLayerConstants.cpp`.
4. **2 extra Physics `s_infinity` floats in Pure (`PHYToBlueprintBuilder.cpp`, `SphericalJointPrototype.cpp`):**
   - GOG emits only 2 `Physics` infinity floats (`0x00AD3830` `Physics::s_infinity` at `0x00C39AE4`, and `0x00AD3840` at `0x00C39AEC`), whereas our split Physics TUs emitted 4 (`JointPrototype.cpp`, `PhysicsWorld.cpp`, `PHYToBlueprintBuilder.cpp`, `SphericalJointPrototype.cpp`). In W18, the unused duplicate `s_infinity` + `D6JointPrototype::InitializeDrives` copies were removed from `PHYToBlueprintBuilder.cpp` and `SphericalJointPrototype.cpp`, and the 2 genuine GOG initializers were annotated in `JointPrototype.cpp` (`0x00AD3830`) and `PhysicsWorld.cpp` (`0x00AD3840`).

---

## 3. Complete Table of All 64 Missing Scalar Initializers (+ 2 Bonus 16-Byte Inits)

### 3.1 Missing `float` (`fld dword`), `double` (`fld qword`), and `int` (`mov eax`) Initializers (64 Rows)

| # | GOG `.text$yc` VA | `addrlib` ID | Pattern | Source VA & Symbol/Value | Dest `.bss` VA & `addrlib` Name | Owning `.cpp` File | Status |
|---:|---|---:|---|---|---|---|---|
| 1 | `0x00ACE380` | 58110 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C1D3D8` *(unnamed)* | `src/App/PlatformWin32.cpp` | **Restored (W16-P2)** |
| 2 | `0x00ACE390` | 58111 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C1D3D0` *(unnamed)* | `src/App/PlatformWin32.cpp` | **Restored (W16-P2)** |
| 3 | `0x00ACE680` | 58138 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C1EB70` *(unnamed)* | `src/Rendering/LightManagerDefault.cpp` | **Restored (W18)** |
| 4 | `0x00ACE690` | 58139 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C1EB68` *(unnamed)* | `src/Rendering/LightManagerDefault.cpp` | **Restored (W18)** |
| 5 | `0x00ACE7C0` | 58148 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C2398C` *(unnamed)* | `src/Online/OnlineFeatures.cpp` | **Restored (W18)** |
| 6 | `0x00ACE7D0` | 58149 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C23990` *(unnamed)* | `src/Online/OnlineFeatures.cpp` | **Restored (W18)** |
| 7 | `0x00ACE8A0` | 58156 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C2AF68` *(unnamed)* | `src/Online/HttpManager.cpp` | **Restored (W16-P2)** |
| 8 | `0x00ACE8B0` | 58157 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C2AF60` *(unnamed)* | `src/Online/HttpManager.cpp` | **Restored (W16-P2)** |
| 9 | `0x00ACE920` | 58159 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C2AFBC` *(unnamed)* | `src/Online/LockerManager.cpp` | **Restored (W16-P2)** |
| 10 | `0x00ACE930` | 58160 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C2AFC0` *(unnamed)* | `src/Online/LockerManager.cpp` | **Restored (W16-P2)** |
| 11 | `0x00ACE980` | 58163 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C2B088` *(unnamed)* | `src/Online/OfferManager.cpp` | **Restored (W16-P2)** |
| 12 | `0x00ACE990` | 58164 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C2B080` *(unnamed)* | `src/Online/OfferManager.cpp` | **Restored (W16-P2)** |
| 13 | `0x00ACEAF0` | 58173 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C2B2D8` *(unnamed)* | `src/Online/DADM.cpp` | **Restored (W16-P2)** |
| 14 | `0x00ACEB00` | 58174 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C2B2D0` *(unnamed)* | `src/Online/DADM.cpp` | **Restored (W16-P2)** |
| 15 | `0x00ACEB10` | 58175 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C2B2EC` *(unnamed)* | `src/Online/PRCContent.cpp` | **Restored (W16-P2)** |
| 16 | `0x00ACEB20` | 58176 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C2B2F0` *(unnamed)* | `src/Online/PRCContent.cpp` | **Restored (W16-P2)** |
| 17 | `0x00ACEB90` | 58180 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C2B3F0` *(unnamed)* | `src/Online/ContentManager.cpp` | **Restored (W16-P2)** |
| 18 | `0x00ACEBA0` | 58181 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C2B3E8` *(unnamed)* | `src/Online/ContentManager.cpp` | **Restored (W16-P2)** |
| 19 | `0x00ACEBB0` | 58182 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C2B570` *(unnamed)* | `src/Online/PRCGUIShared.cpp` | **Restored (W16-P2)** |
| 20 | `0x00ACEBC0` | 58183 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C2B568` *(unnamed)* | `src/Online/PRCGUIShared.cpp` | **Restored (W16-P2)** |
| 21 | `0x00ACEE30` | 58204 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C301F0` *(unnamed)* | `src/Resources/ReadRequestTask.cpp` | **Restored (W16-P2)** |
| 22 | `0x00ACEE40` | 58205 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C301E8` *(unnamed)* | `src/Resources/ReadRequestTask.cpp` | **Restored (W16-P2)** |
| 23 | `0x00ACF1D0` | 58232 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C310FC` *(unnamed)* | `src/Rendering/Material.cpp` | **Restored (W18)** |
| 24 | `0x00ACF1E0` | 58233 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C31100` *(unnamed)* | `src/Rendering/Material.cpp` | **Restored (W18)** |
| 25 | `0x00ACF4F0` | 58256 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C315F4` *(unnamed)* | `src/GUI/GUIManager.cpp` | **Restored (W18)** |
| 26 | `0x00ACF500` | 58257 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C315F8` *(unnamed)* | `src/GUI/GUIManager.cpp` | **Restored (W18)** |
| 27 | `0x00ACF7B0` | 58280 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C31A8C` *(unnamed)* | `src/Rendering/GraphicsStructures.cpp` | **Restored (W18)** |
| 28 | `0x00ACF7C0` | 58281 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C31A90` *(unnamed)* | `src/Rendering/GraphicsStructures.cpp` | **Restored (W18)** |
| 29 | `0x00ACFEE0` | 58340 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C323BC` *(unnamed)* | `src/Audio/SoundManager.cpp` | **Restored (W16-P2)** |
| 30 | `0x00ACFEF0` | 58341 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C323C0` *(unnamed)* | `src/Audio/SoundManager.cpp` | **Restored (W16-P2)** |
| 31 | `0x00ACFF40` | 58344 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C324FC` *(unnamed)* | `src/Audio/CContent.cpp` | **Restored (W16-P2)** |
| 32 | `0x00ACFF50` | 58345 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C32500` *(unnamed)* | `src/Audio/CContent.cpp` | **Restored (W16-P2)** |
| 33 | `0x00ACFF60` | 58346 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C32560` *(unnamed)* | `src/Audio/CContent_FMOD.cpp` | **Restored (W16-P2)** |
| 34 | `0x00ACFF70` | 58347 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C32548` *(unnamed)* | `src/Audio/CContent_FMOD.cpp` | **Restored (W16-P2)** |
| 35 | `0x00AD00A0` | 58355 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C32620` *(unnamed)* | `src/Data/TokenStringObserver.cpp` | **Restored (W16-P2)** |
| 36 | `0x00AD00B0` | 58356 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C32618` *(unnamed)* | `src/Data/TokenStringObserver.cpp` | **Restored (W16-P2)** |
| 37 | `0x00AD0100` | 58359 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C32758` *(unnamed)* | `src/Resources/GdaTables.cpp` | **Restored (W18)** |
| 38 | `0x00AD0110` | 58360 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C32708` *(unnamed)* | `src/Resources/GdaTables.cpp` | **Restored (W18)** |
| 39 | `0x00AD3630` | 58628 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C39594` *(unnamed)* | `src/Animation/AnimationManager.cpp` | **Restored (W18)** |
| 40 | `0x00AD3640` | 58629 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C39598` *(unnamed)* | `src/Animation/AnimationManager.cpp` | **Restored (W18)** |
| 41 | `0x00AD36F0` | 58632 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C398DC` *(unnamed)* | `src/Physics/PhysicsScene.cpp` | **Restored (W18)** |
| 42 | `0x00AD3700` | 58633 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C398E0` *(unnamed)* | `src/Physics/PhysicsScene.cpp` | **Restored (W18)** |
| 43 | `0x00AD3850` | 58646 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C39C94` *(unnamed)* | `src/App/Console.cpp` | **Restored (W16-P2)** |
| 44 | `0x00AD3860` | 58647 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C39C70` *(unnamed)* | `src/App/Console.cpp` | **Restored (W16-P2)** |
| 45 | `0x00AD3950` | 58653 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C39D10` *(unnamed)* | `src/Rendering/TexManager.cpp` | **Restored (W18)** |
| 46 | `0x00AD3960` | 58654 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C39D08` *(unnamed)* | `src/Rendering/TexManager.cpp` | **Restored (W18)** |
| 47 | `0x00AD3B00` | 58667 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C39EE4` *(unnamed)* | `src/Animation/FacialAnimationManager.cpp` | **Restored (W18)** |
| 48 | `0x00AD3B10` | 58668 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C39EE8` *(unnamed)* | `src/Animation/FacialAnimationManager.cpp` | **Restored (W18)** |
| 49 | `0x00AD3B70` | 58672 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C3A0C8` *(unnamed)* | `src/Rendering/D3DGraphicsDriverManager.cpp` | **Restored (W18)** |
| 50 | `0x00AD3B80` | 58673 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C3A0C0` *(unnamed)* | `src/Rendering/D3DGraphicsDriverManager.cpp` | **Restored (W18)** |
| 51 | `0x00AD3DB0` | 58687 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C3B430` *(unnamed)* | `src/Input/InputMapper.cpp` | **Restored (W16-P2)** |
| 52 | `0x00AD3DC0` | 58688 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C3B348` *(unnamed)* | `src/Input/InputMapper.cpp` | **Restored (W16-P2)** |
| 53 | `0x00AD4730` | 58755 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C4BDFC` *(unnamed)* | `src/GUI/ScaleformRenderer.cpp` | **Restored (W18)** |
| 54 | `0x00AD4740` | 58756 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C4BE00` *(unnamed)* | `src/GUI/ScaleformRenderer.cpp` | **Restored (W18)** |
| 55 | `0x00AD4760` | 58758 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C4BE08` *(unnamed)* | `src/Game/CRules.cpp` | **Restored (W18)** |
| 56 | `0x00AD47D0` | 58762 | `mov eax` | `0x00B58E00` (`DAT_00B58E00`, `1`) | `0x00C4BE88` (`g_udpNetworkHandle`) | `src/Network/CNetLayer.cpp` | **Restored (W16-P2)** |
| 57 | `0x00AD47E0` | 58763 | `mov eax` | `0x00B58E04` (`DAT_00B58E04`, `8`) | `0x00C4BE8C` *(unnamed)* | `src/Network/CNetLayer.cpp` | **Restored (W16-P2)** |
| 58 | `0x00AD47F0` | 58764 | `mov eax` | `0x00B58E30` (`DAT_00B58E30`, `0`) | `0x00C4BE90` *(unnamed)* | `src/Network/CNetLayer.cpp` | **Restored (W16-P2)** |
| 59 | `0x00AD4800` | 58765 | `mov eax` | `0x00B58E34` (`DAT_00B58E34`, `1`) | `0x00C4BE94` *(unnamed)* | `src/Network/CNetLayer.cpp` | **Restored (W16-P2)** |
| 60 | `0x00AD4880` | 58769 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C4C0B4` *(unnamed)* | `src/AI/World.cpp` | **Restored (W18)** |
| 61 | `0x00AD4890` | 58770 | `fld qword` | `0x00C15040` (`_Inf`, `+inf`) | `0x00C4C0B8` *(unnamed)* | `src/AI/World.cpp` | **Restored (W18)** |
| 62 | `0x00AD48E0` | 58774 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C4C154` *(unnamed)* | `src/Animation/AnimBase.cpp` | **Restored (W18)** |
| 63 | `0x00AD4DA0` | 58786 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C4C544` *(unnamed)* | `src/Animation/AnimBaseWield.cpp` | **Restored (W18)** |
| 64 | `0x00AD4DD0` | 58788 | `fld dword` | `0x00C14FC8` (`_FInf`, `+inf`) | `0x00C4C59C` *(unnamed)* | `src/Animation/MovementAnimController.cpp` | **Restored (W18)** |

### 3.2 Remaining 2 Missing 16-Byte `.text$yc` Data Initializers (Non-`fld`/`mov eax`)

| # | GOG `.text$yc` VA | `addrlib` ID | Pattern | Source VA & Symbol/Value | Dest `.bss` VA & `addrlib` Name | Owning `.cpp` File | Status |
|---:|---|---:|---|---|---|---|---|
| 65 | `0x00AD01C0` | 58366 | `movzx eax, byte` | `0x00B588D6` (`DAT_00B588D6`, `16`) | `0x00C327F0` *(unnamed)* | `src/App/CClientExoApp.cpp` | **Restored (W16-P2)** |
| 66 | `0x00ACF120` | 58226 | `xor eax, eax; mov [dst], eax; mov [dst+4], eax` | `0` (default ctor) | `0x00C31000` (`ECBase::ECDynArray<Graphics::DeviceStatePair>::s_default`) | `src/Rendering/MaterialStateManager.cpp` | **Restored (W18)** |

---

## 4. Wave 18 Completion Summary (`30` Scalar + `1` `zero_init` Restored, `2` Extra Physics Floats Deduplicated)

All queued items were completed in Wave 18:

- **`src/Rendering/` (10 scalar + 1 zero-init):**
  - `LightManagerDefault.cpp`: `0x00ACE680` (`DAT_00c1eb70`, float) + `0x00ACE690` (`DAT_00c1eb68`, double) — **Restored (W18)**
  - `Material.cpp`: `0x00ACF1D0` (`DAT_00c310fc`, float) + `0x00ACF1E0` (`DAT_00c31100`, double) — **Restored (W18)**
  - `GraphicsStructures.cpp`: `0x00ACF7B0` (`DAT_00c31a8c`, float) + `0x00ACF7C0` (`DAT_00c31a90`, double) — **Restored (W18)**
  - `TexManager.cpp`: `0x00AD3950` (`DAT_00c39d10`, float) + `0x00AD3960` (`DAT_00c39d08`, double) — **Restored (W18)**
  - `D3DGraphicsDriverManager.cpp`: `0x00AD3B70` (`DAT_00c3a0c8`, float) + `0x00AD3B80` (`DAT_00c3a0c0`, double) — **Restored (W18)**
  - `MaterialStateManager.cpp`: `0x00ACF120` (`ECBase::ECDynArray<Graphics::DeviceStatePair>::s_default` zero-init) — **Restored (W18)**
- **`src/Animation/` (7 scalar):**
  - `AnimationManager.cpp`: `0x00AD3630` (`DAT_00c39594`, float) + `0x00AD3640` (`DAT_00c39598`, double) — **Restored (W18)**
  - `FacialAnimationManager.cpp`: `0x00AD3B00` (`DAT_00c39ee4`, float) + `0x00AD3B10` (`DAT_00c39ee8`, double) — **Restored (W18)**
  - `AnimBase.cpp`: `0x00AD48E0` (`DAT_00c4c154`, float) — **Restored (W18)**
  - `AnimBaseWield.cpp`: `0x00AD4DA0` (`DAT_00c4c544`, float) — **Restored (W18)**
  - `MovementAnimController.cpp`: `0x00AD4DD0` (`DAT_00c4c59c`, float) — **Restored (W18)**
- **`src/GUI/` (4 scalar):**
  - `GUIManager.cpp`: `0x00ACF4F0` (`DAT_00c315f4`, float) + `0x00ACF500` (`DAT_00c315f8`, double) — **Restored (W18)**
  - `ScaleformRenderer.cpp`: `0x00AD4730` (`DAT_00c4bdfc`, float) + `0x00AD4740` (`DAT_00c4be00`, double) — **Restored (W18)** (verified by GOG `.text`/`.bss` neighbor order: immediately follows FaceFX `0x00AD4710` and `ScaleformRenderer`'s `g_scaleformVertexCacheEnabled` at `0x00C4BDE4`)
- **`src/Game/` (1 scalar):**
  - `CRules.cpp`: `0x00AD4760` (`DAT_00c4be08`, float) — **Restored (W18)** (verified by GOG `.text`/`.bss`/`.text$yc` neighbor order: `CRules` `0x00A2CB60..0x00A2CE70` immediately precedes `CVirtualMachine` `0x00A2CE80..0x00A320B0` at `.bss` `0x00C4BE44..0x00C4BE48` and `CNetLayer` `0x00AD47B0` at `.bss` `0x00C4BE4C`)
- **`src/AI/` (2 scalar):**
  - `World.cpp`: `0x00AD4880` (`DAT_00c4c0b4`, float) + `0x00AD4890` (`DAT_00c4c0b8`, double) — **Restored (W18)**
- **`src/Physics/` (2 scalar restored, -2 extra TU-split duplicates removed, 2 existing annotated):**
  - `PhysicsScene.cpp`: `0x00AD36F0` (`DAT_00c398dc`, float) + `0x00AD3700` (`DAT_00c398e0`, double) — **Restored (W18)**
  - Deduplicated unused `s_infinity` + `D6JointPrototype::InitializeDrives` from `PHYToBlueprintBuilder.cpp` and `SphericalJointPrototype.cpp`; annotated `JointPrototype.cpp` (`0x00AD3830`) and `PhysicsWorld.cpp` (`0x00AD3840`) — **Done (W18)**
- **W16 Agent 1/2 files (4 scalar):**
  - `src/Online/OnlineFeatures.cpp`: `0x00ACE7C0` (`DAT_00c2398c`, float) + `0x00ACE7D0` (`DAT_00c23990`, double) — **Restored (W18)**
  - `src/Resources/GdaTables.cpp`: `0x00AD0100` (`DAT_00c32758`, float) + `0x00AD0110` (`DAT_00c32708`, double) — **Restored (W18)**
