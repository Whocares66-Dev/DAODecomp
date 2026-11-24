# TXL: the texture handle chain (2026-11-24)

Task: Graphics::Texture on the real Multithreading list and SynchSafePointer headers with no private copies, its includers
moved onto them, PendingLoads::QueueLoad off `DAO_SSPL_LEGACY`.

## Result

Reach of every changed header (Texture.h, TextureLoadTask.h, TextureLoadTaskPool.h, the new PendingLoads.h, StringMap.h):
27 units, 56 annotated functions. Master (git archive of 4f9434068 in scratch, checked the same way): 50 MATCH. Here: 52
MATCH, every file compiles, nothing newly failing. One function got worse by bytes (AddBlock, below).

| Function | Master | Here |
|---|---|---|
| TextureLoadTaskPool::Free 0x00849C80 | D12 (s_default name) | MATCH |
| TextureLoadTaskPool::FreeAll 0x00849DA0 | D4 | MATCH |
| TextureLoadTaskPool::Alloc 0x0084A580 | D8 | D4 (0 bytes differ; name only, see 1) |
| TextureLoadTaskPool::AddBlock 0x0084A4D0 | D4 (0 bytes differ, name only) | D4, unchanged: kept as master has it, in its own file on a file-local private view (see below) |
| PendingLoads::QueueLoad 0x0084ACC0 | D4 (name) | D4 (0 bytes differ; same name, see 2); off DAO_SSPL_LEGACY |

All other functions in the reach: MATCH before and after.

## Done

- **include/Graphics/Texture.h** drops its private `SynchSafePointerListBase`/`SynchSafePointerList` and includes the real
  `Multithreading/SynchSafePointerList.h`.
- **Private `SynchSafePointer` removed from all of its includers**, each now `SynchSafePointer<Graphics::Texture>` from the
  real header (ctor 0x00534A70, copy 0x004F71A0, Release 0x00538F30, operator= 0x004F4710 / 0x00458420, Get 0x004621C0):
  LockMaskTextures 0x005B2CC0, UnlockMaskTextures 0x005B2E40 (was `<ResourceHandle>`), MakeTextureHandle 0x008456D0,
  GetMemoryFootprint 0x00846680 (also: its private `std::wstring`, `std::_Tree` and `Core::Map` are now `ECBase::ECString`
  and the real `Map<K,V>`), LoadTextureResource 0x00846B90 (private `ResourceHandle` base gone), CreateRenderTarget
  0x00847330, LoadWithD3DX 0x00845910, LoadEnvMap 0x0055FED0 (its private `ResourceHandle` class gone). All MATCH.
- **include/TexManager/TextureLoadTask.h** rewritten on the real `Multithreading::Task` (no private Task or non-template
  SynchSafePointer), `ECString name`, `SynchSafePointer<Texture> texture`, `Resources res`. TextureLoadTask.cpp
  (ctor 0x0084A840, dtor 0x0084A8C0, Execute 0x0084A930) MATCH on it, with `ownsNative` and `UnlockMutex()` instead of byte
  pokes and a cast to Mutex.
- **include/TexManager/TextureLoadTaskPool.h** on the real `ECDynArray` and `Mutex` (no private `std::vector`, `ECDynArray`
  or `TextureLoadTask` stand-in; the macro-rename pile in QueueLoad is gone). `blocks` is `ECDynArray<void*>`, `freeList`
  `ECDynArray<unsigned int>` (the constructor calls 0x005D27A0 and 0x0040D610 differ, so the two types differ).
- **New include/TexManager/PendingLoads.h**: `PendingLoads : StringMap<TextureLoadTask*, ECString>` + `pool` at +0x48
  (0x8C). The three PendingLoads files (ctor 0x0084AA60, dtor 0x0084AAC0, QueueLoad 0x0084ACC0) are on it; the dtor walks the
  real `StringMap::First/GetValue/Next`; QueueLoad has no private ResourceHandle, hash_map or TextureLoadTask copy.
- **include/StringMap.h**: `template<class T, class K = std::wstring>` (the key was hard-wired to `std::wstring`; Morph keeps
  the default and is unchanged, PendingLoads uses `ECBase::ECString`, as the project rule says the engine's containers do).

## Explicit specializations used (members the exe calls out of line)

`std::vector<void*>::push_back(void* const&)` 0x006F1340 (keeps AddBlock's `count` slot in memory),
`std::vector<int>::size()` 0x0067D390 (declared for `int` so the other vectors' inline size() stays inline; the dtor's loop
reaches it through a one-line helper), `std::vector<void*>/<unsigned int>::_Tidy()` 0x0046C760 with the matching inline
`~ECDynArray`, `StringMap<TextureLoadTask*,ECString>::StringMap(T)` 0x0084A7D0,
`stdext::hash_map<ECString,TextureLoadTask*>::operator[]` 0x0084A670, `std::list<...>::clear` and
`vector<...>::_Assign_n` for the pending map. No `namespace std` block of our own, no renaming #define.

## Not done / still open

- **AddBlock 0x0084A4D0 (D11)**: the bytes match except the vector's first pointer is in eax where the exe has ecx
  (the byte-offset counter stays in [esp+0x14] as in the exe). Tried: local `first`, `RawFirst()` repeated, `size()`,
  `Count()`, byte-offset pointer arithmetic, a local list reference (needed for `add ebp,0x10`). Master matched it only
  through a private `std::vector` with a hand-rolled iteration.
- **ECString::ToLowerAscii** (see names, 2): QueueLoad still declares a one-method `class String : ECString` because
  include/ECBase/ECString.h (not mine) lacks the member.
- Texture.cpp still carries its own `Graphics::NativeTexture` and a global `NativeTexture` stand-in (the native texture's
  vftable is not settled; Texture2D.h/TextureCubeMap.h/TextureVolume.h exist), and TextureManager has no header: about
  twenty TexManager files and eight others each declare a private `TextureManager`. A real include/TexManager/TextureManager.h
  (0xB4+: map04 +4, map34 +0x34, vec64 +0x64, flags +0x74/0x75, str78, ssp94, submitResource +0x9C, texturePool, pendingLoads
  +0xA4, mipSkip, mutexB0) is the next step; the files above keep small local views of it.
- `DAO_SSPL_LEGACY` is still defined by four units (GetTree, AcquireItem handler, BuildPrimitiveBlueprint, ~Morph); QueueLoad
  is no longer one. The branch itself stays until they move.
- AddMorphTargets 0x0054EE40 (reaches StringMap.h through Morph.h) still has its own `namespace std` block: not touched.

## Overlaps for the owners

- include/ECBase/ECString.h needs `ECString ToLowerAscii() const;` (0x004C3970; hidden result pointer, ret 0).
- Everything else touched is Texture-chain: no game-object headers, Renderer/FrameBuffer*, GraphicsDriver.h, AnimationTree/
  AnimationManager headers, Scaleform root headers or the SynchSafePointer headers.

## Names for the address library (exe evidence)

1. 0x00849C50 is the library's `ECDynArray<void*>::operator[]`; its one caller in the pool is TextureLoadTaskPool::Alloc
   0x0084A580 (+0xB2: `mov ecx,edi` with edi = this+0x10, `push eax` = the index, result dereferenced). That array is built
   with the `<unsigned int>` constructor 0x0040D610 (+0x3C of 0x0084A740), so 0x00849C50 is
   `ECDynArray<unsigned int>::operator[]` (the checked accessor emitted out of line; same body as `At`).
2. 0x004C3970 `ECBase::ECString::ToLowerAscii() const`: QueueLoad calls it on its `String*` argument with a hidden result
   pointer (+0x56).
3. 0x0067D390 `std::vector<unsigned int>::size` is also called on a pointer vector: TextureLoadTaskPool::~TextureLoadTaskPool
   0x00849DF0 (+0x3A, +0x72) calls it with ecx = this (the `blocks` vector of pointers). One folded body.
4. 0x0084A670: the key of `PendingLoads`' hash_map is `ECBase::ECString` (QueueLoad passes the `ECString` its
   ToLowerAscii returned), not `std::wstring`.

## structs.csv evidence

| Struct | Offset | Type | Field | Evidence |
|---|---|---|---|---|
| TexManager::TextureLoadTask | size | 0x48 | | 0x0084A4D0 `lea eax,[ebx+ebx*8]; add eax,eax` x3 (count*0x48 passed to operator new); `add edi,0x48` per task (+0x9E) |
| TexManager::TextureLoadTask | 0x18 | ECString | name | 0x0084A930 Execute passes it to LoadTextureResource; QueueLoad 0x0084ACC0 assigns `*name` (operator= 0x004C2AB0) and appends ".dds" |
| TexManager::TextureLoadTask | 0x34 | SynchSafePointer<Texture> | texture | QueueLoad copies the handle in with operator= 0x004F4710; Execute reads it through Get 0x004621C0 |
| TexManager::TextureLoadTask | 0x3C | int | flag | QueueLoad stores its `flag` argument; Execute passes it as LoadTextureResource's last argument |
| TexManager::TextureLoadTask | 0x40 | bool | done | Execute's tail `mov byte ptr [..+0x40],1` |
| TexManager::TextureLoadTask | 0x44 | Resources | res | QueueLoad `Resources::operator=` 0x004D5900; Execute `State()` 0x004D5530 |
| TexManager::TextureLoadTaskPool | size | 0x44 | | members below end at +0x44 (Mutex 0x20 at +0x24) |
| TexManager::TextureLoadTaskPool | 0x00 | ECDynArray<void*> | blocks | 0x0084A740 +0x2A `call 0x005D27A0` with ecx = this; AddBlock pushes each block through push_back 0x006F1340 |
| TexManager::TextureLoadTaskPool | 0x10 | ECDynArray<unsigned int> | freeList | 0x0084A740 +0x3C `call 0x0040D610` with ecx = this+0x10; Free calls IndexOf 0x0063C4B0 on it |
| TexManager::TextureLoadTaskPool | 0x20 | int | unk20 | 0x00849C80 +0x7B `add [edi+0x20],-1` (tasks in use) |
| TexManager::TextureLoadTaskPool | 0x24 | Multithreading::Mutex | mutex | 0x0084A740 +0x54 `call 0x004CB280` with ecx = this+0x24 |
| TexManager::PendingLoads | size | 0x8C | | 0x008470B0 (TextureManager ctor) allocates it; StringMap<T> is 0x44 + 4 (0x0084AAC0 reaches `pool` at +0x48) |
| TexManager::PendingLoads | 0x48 | TextureLoadTaskPool | pool | 0x0084AA60 `call 0x0084A740` on this+0x48 |

## AddBlock 0x0084A4D0: kept on master's private view

On the real `ECDynArray` form AddBlock is D11 (11 bytes: the vector's first pointer is in eax, the exe has ecx; the rest,
including the `count` slot in memory and the `add ebp,0x10` list reference, matches). Levers tried after the coordinator's
list, all 11 or worse (58 where the push_back body changes `count`'s slot): (a) `push_back` declared only (11), not
declared at all (58), `template<> inline __declspec(noinline)` with a visible body (58); (b) `blocks` pushed as
`vector<unsigned int>` (11); (c) a named local for the block (58) or a temporary (58); plus eight shapes of the
first-pointer test and the offset arithmetic (11 to 66). So the function lives in its own file,
src/Rendering/0x0084A4D0_TexManager_TextureLoadTaskPool_AddBlock.cpp, exactly as master had it (master's private pool view
inlined in that file only: D4, 0 bytes differ, name complaint on `s_default`), and is gone from TextureLoadTaskPool.cpp.
Result over the 27 units: 52 MATCH (master 50), no function worse than master. Open: the original's `first` in ecx.

## TXL2: freeList's element type, AddBlock back in TextureLoadTaskPool.cpp

The premise "both arrays are `ECDynArray<void*>`" does not hold in the exe: the destructor's loop over `blocks` reads
the default at 0x00C2C10C (the library's `ECDynArray<void*>::s_default`, row 100260), while Free, FreeAll, AddBlock and
Alloc read 0x00C39ED0 for the free list (row 102669, which is labelled `<void*>` but is a different instantiation, so a
different element type). With `freeList` as plain `ECDynArray<void*>` the checker reports the two defaults as one name at
two addresses (destructor and Alloc/ctor go to D4). So `freeList` is `ECDynArray<TexManager::TextureLoadTask*>` (a pointer
type of its own: its own `s_default`; values are task pointers, which is what the list holds), `blocks` stays
`<void*>`; the `_Tidy` and destructor specialisations in the header follow. The count constructor 0x0040D610 is still
the 4-byte fold, so the constructor stays MATCH. Name for addr-lib-agent (not sent; the element type is inferred):
0x00C39ED0 is `ECDynArray<TextureLoadTask*>::s_default`, not `<void*>`.

AddBlock 0x0084A4D0 now MATCHES on the real header, in TextureLoadTaskPool.cpp in address order; its private-view file is
deleted. The element type was the cause of the register order (eax/ecx); the loop's first-pointer test is written as
`if (idx < list.Count()) { slot = list.RawFirst(); _ReadWriteBarrier(); (char*&)slot += count; } else { slot = &s_default; }`
and the resize is `list.Resize(idx + n)` (the one-argument out-of-line body; `resize` pushes a second argument).
Alloc 0x0084A580 is unchanged: 0 bytes differ, name complaint only (`At` against 0x00849C50's `operator[]`).

Measured against master (git archive in scratch/m), same checker, units that include TextureLoadTaskPool.h
(TextureLoadTaskPool.cpp, AddBlock file, PendingLoads x3): master 7 MATCH of 8 functions-in-those-files counting
AddBlock as D4 (Free, FreeAll, dtor, ctor, AllocateTask, PendingLoads ctor/dtor); now 8 MATCH (AddBlock added). Alloc and
QueueLoad stay D4 (0 bytes differ) as on master. No MATCH lost.

### TXL2 follow-up: the `_ReadWriteBarrier()` shim

The real-header AddBlock above matched only with `_ReadWriteBarrier()` around the slot arithmetic, which the original
would not have. Without the two barriers it is D66 (174 bytes against 175, 62 bytes differ from +0x68, the register
allocation of the slot loop changes). Worse than name-only, so AddBlock is back in its own file,
src/Rendering/0x0084A4D0_TexManager_TextureLoadTaskPool_AddBlock.cpp, on master's private view (D4, 0 bytes, as master).
The barrier is what pins the exe's `first` in ecx on the real type; the shape without it is an open lead.
The `freeList` element-type change stays (`ECDynArray<TextureLoadTask*>`). `Resize` is the member the exe's one-argument
call matches (`resize` pushes a second argument), kept. Final result for the pool file: Free, FreeAll, destructor,
constructor, AllocateTask MATCH; Alloc D4 (0 bytes); AddBlock D4 (0 bytes): equal to master, no MATCH lost.
