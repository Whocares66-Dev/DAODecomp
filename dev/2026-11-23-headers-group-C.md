# Shared stand-in headers, group C (2026-11-23)

Group C of `build/out/header-groups.json`: 15 shared headers with a stand-in `std::wstring`, 204 units that include them
directly or through other headers (`build/groupC/setup.py`). Baseline on master fe0e15d4e: 204 units, 203 compile,
238 functions, 182 MATCH; 56 fail, 44 of them on `ECString` names alone, 7 on `ECDynArray<T>::s_default`.

## Done

| Change | Units | Result |
|---|---:|---|
| `Renderer/FBEffectRequest.h` on `ECBase::ECString`; `QueueFBEffectRequest` takes `const ECString&` | 3 | none worse |
| `SaveLoadProxy::HandleMessage_SaveGameMessage`: `PlayGUISound(0x46, L"Click")` with `PlayGUISound(int, const ECString&)`, the placement-new `GUISoundString` stand-in removed | 1 | MATCH (was score 8) |

All 204 units after: 183 MATCH (+1), none worse.

## Measured: each header switched to the real string, per variant (`build/groupC/survey.py`, `survey.jsonl`)

The `ec` variant is `ECBase::ECString`, `std` is `<string>` plus explicit specializations (stage 1b's destandin).
"Worse" counts includer units that lose a MATCH, get a worse score, or stop compiling.

| Header | Units | ec worse | std worse | What breaks (first error, most units) |
|---|---:|---:|---:|---|
| AddInRecord.h | 15 | 15 | refused | includers rename `ECBase`/`std` and use its stand-in vector + ECDynArray copy |
| AddInItem.h | 15 | 15 | refused | the same, and a stand-in `std::pair` in the includers |
| SetFullScreenGUIMessage.h | 19 | 16 (+3 gained) | 9 | the RegisterHandler chain (below); handlers' own placement `operator new` and `JournalName`-style string storage |
| Renderer/FrameBufferFilter.h | 14 | 3 | refused | the header is a macro switchboard for its includers' renames (`FilterStd`, `FrameBufferFilterStd`) |
| SaveGameMessage.h | 8 | 3 | 7 | the RegisterHandler chain; two registration templates that need the switch first |
| DisplayFloatyMessage.h | 7 | 5 | 4 | RegisterHandler chain (2), registration files' stand-in fields, a placement `operator new` |
| BuyDownloadMessage.h | 5 | 4 | 5 | RegisterHandler chain; GUILogin::Close loses its MATCH |
| GUI/ScaleformAtlas.h | 4 | 3 | 3 | the header is stand-ins only (vector, list, StringMap, an ECDynArray copy); includers `#define std` around it |
| SetClientOptionMessage.h | 4 | 4 | 3 | RegisterHandler chain; HandleMessage reads the stand-in's fields |
| Graphics/MaterialShader.h | 3 | 3 | 3 | includers `#define std`/`wstring` around it and build strings in raw storage |
| D3DDriver/D3DVertexShader.h | 2 | 2 | refused | the header also fakes `std::string`, `std::vector` and the class's own string fields |
| StopMovieMessage.h | 2 | 2 | 1 | RegisterHandler chain; GuiFSCommand passes a stand-in `std::wstring` |
| ScriptVariableNames/String.h | 30 | 24 | 30 | the 17 GET/SETLOCAL* commands build ScriptVariableKey in raw storage (`#define pad0 pad0; wstring()` hack); 11 lose their MATCH under the real type |
| Graphics/SceneContainers.h | 74 | 74 | refused | 57 includers carry their own `std::allocator`/vector blocks that collide with `<string>` |

## The blocker shared by every message header (outside group C)

Each message class has a `RegisterHandler_<Message>` file that includes `Messages/Private/MemberFunctionMessageHandler.h`.
That header `#define`s `std`, `Messages` and `MessageRegistry` and includes `CTlkTable.h`, which defines its own
`ECBase::ECString : public std::wstring`. Once a message header includes the real `ECBase/ECString.h`, every
RegisterHandler unit fails with C2011 (`ECBase::ECString` redefinition). All 8 RegisterHandler files in group C MATCH today,
so no message header can switch until `MemberFunctionMessageHandler.h` and `CTlkTable.h` stop defining their own
library and engine types. Neither header belongs to any group; the same applies to groups A, B and D's message
headers. Measured gain waiting behind it in group C alone: SetFullScreenGUIMessage.h +3 at once, and the registration
templates of SaveGameMessage, DisplayFloatyMessage, SetClientOptionMessage and BuyDownloadMessage (each its two
RegisterText / RegisterBindingText files) onto `Messages/MessageFactoryRegistry.h`.

## What is left, by cause

1. The RegisterHandler chain above (`MemberFunctionMessageHandler.h` + `CTlkTable.h`): blocks the 6 message headers.
2. Headers that are stand-ins through and through, where the class itself has to be rebuilt from the exe:
   `GUI/ScaleformAtlas.h`, `D3DDriver/D3DVertexShader.h`, `AddInRecord.h`, `AddInItem.h`, `Renderer/FrameBufferFilter.h`.
3. Includers that carry their own library blocks (`std::allocator`, `vector`, `pair`) under `#define std X`:
   all 74 of `SceneContainers.h`'s, most of `AddInItem.h`'s. Each is a file-by-file rewrite.
4. `ScriptVariableNames/String.h`: the 17 GET/SETLOCAL* script commands share one shape (a ScriptVariableKey built in raw
   storage next to a string). They need the real `ScriptVariableKey.h`, which the Game fork measured breaking 28 of 30
   includers, and the question of whether the original's string local carries a /GS cookie settled first.
