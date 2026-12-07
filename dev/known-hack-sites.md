# Known hack sites and why they stay

Each entry is a site where a hack (forced inlining, noinline, barrier, pragma) is still needed for the object to
match. The comparison is per function: status, size, first differing instruction. Do not retry these blindly.

## Per-unit inlining behaviour (inline_depth, noinline instantiations)

Several units behave as if they were compiled with a different inlining setting from the rest: small std::vector /
ECDynArray members the exe calls out of line (size, resize, push_back, empty) are inlined by default here.
Wherever the exe calls such a member out of line, the source carries `__pragma(inline_depth(0))` or an explicit
`__declspec(noinline)` instantiation. These cannot be removed one site at a time; the original most likely had a
per-unit (or per-region) inlining setting.

Functions that stay out of line (exe evidence: a `call` to the member where default inlining would expand it):
- CVirtualMachine.cpp GrowArrayForElement (size() and resize() of ECDynArray<int/float/unsigned/void*/ECString*>),
  called from WriteTypedArrayElement; WriteTypedArrayElement 0x00A2EC20 breaks without the helper shape.
- InputBinding.cpp `std::list<unsigned int>::push_back` and `std::pair<iterator,bool>::pair` explicit noinline
  instantiations (0x0089xxxx COMDATs the exe calls).
- InputBinding.cpp InputBinding::FirstKey / SecondKey (0x008910E0 / 0x008910F0): defined in the same unit as their
  callers; without noinline `Input::AxisPair` 0x00892670 inlines them and is 276 bytes against 278.
- Console.cpp `std::vector<ECString>::empty()` noinline instantiation (Update calls it out of line).

## Helpers that must stay `__forceinline` (a by-value argument temporary is visible in the exe)

- Pool.cpp CanGrowPool / GrowInPlacePool, `ECPrivate::Pool::Reallocate` 0x004BA9D0 (715 bytes). As members marked
  plain `inline` they stay out of line (501 bytes). With both bodies written into Reallocate the function is
  686-690 bytes: the exe stores the by-value parameter copy (`mov eax,[esp+0x18]; test eax,eax; mov [esp+0x18],eax`
  at +0xE2), which only an inlined call with arguments produces.
- Console.cpp TrimCommand, `Console::ExpandNestedCommands` 0x00841660 (1207 bytes). The two uses written out in place
  give 1191 bytes.
- GroupedInputMappings.cpp RegisterNamedMember (by-value ECString argument), `GroupedInputs::GroupedInputs`
  0x00894140 (835 bytes). Writing the five blocks in place gives 865 bytes and adds a /GS cookie.
- Pool.cpp / StringPool.cpp GetBlockFlags / SetBlockFlags: hand-inlined `block->flags |= 2` changes
  `Pool::DebugReport` 0x004BA270 (cases 6/7: the exe loads the flags into a register and stores it back after
  `or`, 3 bytes longer than `or byte ptr`) and `StringPool::DebugReport` 0x004BB100. They are plain `inline` now.

## Volatile and barrier sites

- InputModes.cpp InputModes::AllowsInput 0x0088EDE0: `volatile bool found`. A plain `bool found = false; if (!found)
  found = group->AllowsInput(...)` gives 346 bytes against 367. The exe stores `found = 0`, tests the callee result
  and stores `found = 1` through a stack slot (`mov byte ptr [esp+0x13],0 ... je ... mov byte ptr [esp+0x13],1`),
  i.e. `found = false; if (r) found = true;` on a variable that lives in memory.
- PlayerSteering.cpp PlayerSteering::Update 0x00764150: `_ReadWriteBarrier()` after the ApplySteering path.
  Without it the three identical tails (`mov byte ptr [esi+0x25],0; pop esi; ret 4`) are merged and every jump target
  moves by 0x11. The exe keeps three separate tails (+0x62, +0x73 and the shared fall-through target).
- Cutscene.cpp ActionPlayAnimation::ApplyGadStep 0x007D92E0: the rotation-key address is built from two volatile
  loads (`gadRotation.data`, `gadRotation.offset`); `ListPointer::EntriesAt` there changes the register scheduling.
- RawInputWin32.h `volatile int cursorX/cursorY/previousCursorX/previousCursorY/mouseX`: all five are needed for the
  constructor 0x0087F890. With none volatile the constructor emits `lea ecx,[esi+0x2c]` / the `[esp+0x38]` store
  before the vftable store (the exe stores the vftable at +0x2F first); every 1-4 field subset I tried (all 30)
  still differs in some function, so only the full set matches. The `const_cast<int &>` reads in ReadMouse
  (0x0087FF40) and PlatformWin32::HoldCursor (0x00414630) are needed too: without them ReadMouse is 1484 bytes
  against 1417 and HoldCursor 208 against 206 (the exe reads those fields non-volatile there).

## Removed this way (for reference)

SendChildren (two loops written in place in ScriptDebugger::SendVariable), StoreMessage (AddMessage uses the real
ECDynArray members), DispatchMapped (written into InputMapper::Dispatch), the two folded RawInputWin32 getters
(out-of-line members), and about 85 `__forceinline` helpers replaced by plain `inline`.

## ClientScriptCommand::GETLOCALSTRING (0x006D6210)

The exe keeps the float result and the script variable key at the same stack address:

- `FLDZ; FSTP [ESP+0x14]` at 0x006D624B initialises the float result.
- Every branch passes `LEA ECX,[ESP+0x14]` as `&key` (0x006D634F, 0x006D63C4, 0x006D643D) and the float branch stores
  the result back with `FSTP [ESP+0x14]` (0x006D63D0): the key (8 bytes, +0x14..+0x1B) and the float share one slot.
- The object id is at +0x1C (`LEA EAX,[ESP+0x1C]` at 0x006D6270), the frame is 0x64.

Separate block-local `ScriptVariableKey key(...)` objects give a 0x68 frame (the keys do not share the float's slot), and a
placement new adds a null-check temporary (also 0x68). The source therefore keeps one `locals` struct
`{ union { float fval; int keyStorage[2]; }; int objectId; }` and builds the key in `keyStorage` with the explicit constructor
call `key.ScriptVariableKey::ScriptVariableKey(table, &name, 1)` (3 sites; the same in-place construction the exe does).

## ISceneInstance::UpdateSky (0x00538FA0)

`sky[5..8] = atmosphere->v120..v150` is a 64-byte struct copy. Assigning `Math::Matrix4x4f` instead compiles 8 bytes longer;
no ordinary 64-byte engine type copies the same way, so the local `SkyMatrix { int data[16]; }` stays.

## Scaleform renderer (unmarked, tracked here until removed)

- `src/GUI/ScaleformRenderer.cpp`, `Renderer::ScaleformRenderer::ApplyFillTexture` (0x00A20020): the
  `texgenX[stage]` argument of the first `SetShaderParameterData` call is read through a
  `static_cast<D3DDriver::ShaderParameter *const volatile &>`. Without the volatile reference the compiler
  hoists the argument loads above the float stores (60 bytes differ). Remove it once the function matches
  without it.

Each entry: where, why it is needed, what removes it.

## SelectionBox::CreateGraphics 0x00555000: LiteralWString storage
- Site: src/Rendering/SelectionBox.cpp, `LiteralWString` (an `unsigned storage[7]` holding a placement-built ECString) and the `(ECBase::ECString *)name.storage` cast in CreateGraphics.
- Why: with a real `ECBase::ECString` local the function gets a /GS security cookie (428 bytes against the original 424; the cookie load/xor/store lines are the whole difference, plus the shifted frame). A placement-new variant with a pointer local is 430 bytes. The original builds an ECString on the stack with no cookie, and the reason is not found.
- Removed by: finding why the original frame has no cookie around an ECString local (check how other original functions with ECString locals are protected), then using a plain `ECBase::ECString name(L"ScreenSpace")`.

## Float4 vs VectorUA4f (two casts)
- Sites: src/Rendering/Morph.cpp `Morph::NodeInfo::ApplyMaterialParams` (reinterpret_cast of the `Map<unsigned,Float4>` value to `const VectorUA4f &` for `MaterialObjectInstance::SetParameter`); src/Rendering/ObjectNode_GetWorldRotation.cpp `ObjectNode::GetOrCreateVector4ArrayParameter` (reinterpret_cast of a local `ECDynArray<Float4>` to `ECDynArray<VectorUA4f> *`).
- Why: both types are 16-byte unaligned vectors and the constructor 0x004D4DD0 is shared, so they are most likely one type in the exe. The address library names the Float4 symbols at fixed addresses: std::vector<Float4>::resize 0x0046C420, Float4::Zero 0x004D4E50, Map<unsigned,Float4>::Map 0x005010F0, and others. A typedef now would make daocheck report name mismatches. A temporary VectorUA4f instead of the cast adds a 16-byte local and breaks the match (Morph: 518 bytes differ).
- Removed by: the address-library owner renaming those Float4 entries to the VectorUA4f names, then `typedef VectorUA4f Float4` (or the reverse); both casts then go.

## Vector3::CopyXYZ(const void *)
- Callers (about 50) pass Vector3, Vector3f, Vector4f, float arrays and record fields; one float-triple type needs those types unified first.
## Kept in src/Conversation and src/Save

Each site below was tried on its own: the barrier/volatile/noinline token was removed in a copy of the file and the
per-function daocheck result (match, score, size, original size, byte diffs) compared with the unmodified file.
A site is listed when removing it changes at least one function. Sites whose removal changed nothing were removed
(tools: a per-site try script; removal verified per function again after applying).

| file | kind | site (text) |
|---|---|---|
| src/Save/SaveLoadLookAt.cpp | volatile | `static_cast<volatile float &>(eyeOffsetRotation.w) = 1.0;` |
| src/Save/SaveLoadLookAt.cpp | volatile | `static_cast<volatile float &>(neutralOffset.w) = 1.0;` |
| src/Save/SaveLoadLookAt.cpp | volatile | `((volatile float &)eyeOffsetRotation.w) = one;` |
| src/Save/SaveLoadLookAt.cpp | volatile | `((volatile float &)neutralOffset.w) = one;` |
| src/Conversation/CAmbientDialogManager.cpp | noinline | `inline __declspec(noinline) float Vector3::Magnitude(const Vector3 &v)` |
| src/Conversation/CConversation.cpp | barrier | `(value == DeactivateOnStart && (_ReadWriteBarrier(), true)))` |
| src/Conversation/CConversation.cpp | barrier | `(value == DeactivateOnEnd && (_ReadWriteBarrier(), true)))))` |
| src/Conversation/CConversation.cpp | noinline | `template __declspec(noinline) bool std::vector<unsigned int>::empty() const;` |
| src/Conversation/CConversation.cpp | noinline | `template <> inline __declspec(noinline) ECBase::ECDynArray<Conversation::Participant>::ECDynArray(unsigned int` |
| src/Save/SaveGame.cpp | volatile | `static __forceinline unsigned int GetFieldOffset(const volatile Gff4::Field *field)` |
| src/Save/SaveGame.cpp | volatile | `AddOffset(*(volatile int *)&blockOffset, GetFieldOffset(static_cast<volatile Gff4::Field *>(f))),` |
| src/Save/SaveGame.cpp | noinline | `template __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair();` |
| src/Save/SaveGame.cpp | noinline | `template __declspec(noinline) void std::list<ECFileAccess::DirectoryEntry>::clear();` |
| src/Save/SaveLoadProxy.cpp | barrier | `_ReadWriteBarrier();` |
| src/Save/SaveLoadProxy.cpp | barrier | `_ReadWriteBarrier();` |
| src/Save/SaveLoadProxy.cpp | barrier | `_ReadWriteBarrier();` |
| src/Save/SaveLoadProxy.cpp | volatile | `void SaveLoadProxy::ReadMetaClass(Gff4::StructReader reader, void *destLocString, unsigned int *volatile outCl` |
| src/Save/SaveLoadProxy.cpp | volatile | `int kind = saves.At(0, static_cast<SaveFileInfo **const volatile &>(saves.storage.first))->saveType.Get();` |
| src/Save/SaveLoadProxy.cpp | volatile | `volatile bool done = false;` |
| src/Save/SaveLoadProxy.cpp | noinline | `template __declspec(noinline) void std::list<ECFileAccess::DirectoryEntry>::clear();` |
| src/Save/SaveLoadProxy.cpp | noinline | `inline __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair()` |
| src/Save/SaveLoadProxy.cpp | noinline | `inline __declspec(noinline) ECFileAccess::DirectoryEntry *ECBase::ECList<ECFileAccess::DirectoryEntry>::front(` |
| src/Save/SaveLoadProxy.cpp | noinline | `template __declspec(noinline) std::vector<SaveLoadProxy::SaveEntry>::~vector();` |
| src/Save/SaveLoadProxy.cpp | noinline | `template <> inline __declspec(noinline) bool DefaultSet<int>::Contains(const int *key)` |
| src/Save/SaveLoadProxy.cpp | noinline | `template <> inline __declspec(noinline) void DefaultSet<int>::Insert(const int *value)` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_WriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | volatile | `static __forceinline float RoundFloat(volatile float x)` |
| src/Conversation/Cutscene.cpp | volatile | `return &((EC::Cutscene::Actor::ClipRecord *volatile &)arr.RawFirstRef())[i];` |
| src/Conversation/Cutscene.cpp | volatile | `__forceinline double TimeValue(const volatile float &x)` |
| src/Conversation/Cutscene.cpp | volatile | `((Graphics::IBaseObject *volatile &)model)->SetOrientation(&quaternion);` |
| src/Conversation/Cutscene.cpp | volatile | `volatile float &fraction = scalar.value;` |
| src/Conversation/Cutscene.cpp | volatile | `void EC::Cutscene::Actor::RemoveAnimationsNotCovering(volatile float time)` |
| src/Conversation/Cutscene.cpp | volatile | `*(volatile float *)&zero.x = 0.0f;` |
| src/Conversation/Cutscene.cpp | volatile | `*(volatile float *)&clipTravelOrientation.w = pf[3];` |
| src/Conversation/Cutscene.cpp | volatile | `int tgt = *(volatile int *)&crustTarget;` |
| src/Conversation/Cutscene.cpp | volatile | `*(volatile unsigned int *)&gadRotationListOffset + 4,` |
| src/Conversation/Cutscene.cpp | volatile | `float z = Gff4::ReadFloat((void *volatile &)gadPositionData, gadPositionListOffset + 4 + (positionStart + 2) *` |
| src/Conversation/Cutscene.cpp | volatile | `rotation.x = Gff4::ReadFloat((void *volatile &)gadRotationData, gadRotationListOffset + 4 + rotationStart * 4)` |
| src/Conversation/Cutscene.cpp | volatile | `unsigned offset = *(volatile unsigned *)(entry + 4);` |
| src/Conversation/Cutscene.cpp | noinline | `template __declspec(noinline) void std::list<EC::Cutscene::Actor *>::push_back(EC::Cutscene::Actor *const &);` |
| src/Conversation/Cutscene.cpp | noinline | `template __declspec(noinline) void NoiseVector::resize(size_type);` |
| src/Conversation/Cutscene.cpp | noinline | `template __declspec(noinline) void CurveVector::resize(size_type);` |
| src/Conversation/Cutscene.cpp | noinline | `template __declspec(noinline) void std::list<void *>::push_back(void *const &);` |
| src/Save/SaveLoadLookAt.cpp | volatile | `static_cast<volatile float &>(eyeRotation.w) = 1.0; and ((volatile float &)eyeRotation.w) = one;  (kept as a pair)` |

## Stand-ins in src/Game/CCPlaceable.cpp (attempted replacements, all negative)

All measured with daocheck on CCPlaceable.cpp; every variant was reverted.

| Stand-in | Real code wanted | Variants tried and result |
| --- | --- | --- |
| `SaveTemplate : Gff4::Template` (adapter around AddField) in BuildSaveTemplate 0x00751c30 | plain `Gff4::Template` with `local.AddField(id, Gff4::FieldType(n))` | The exe calls Template::AddField out of line (0x004860F0, `ret 8`), building the by-value FieldType in place (`push ecx; mov eax,esp; mov [eax],n`) with NO `mov [esp+0x3c],esp`. Variants: AddField moved out of line (defined in OnlineFeatures.cpp under the 0x004860F0 annotation) with the head's FieldType (user copy ctor): 670 bytes vs 614, extra esp store before every call. Same with a `throw()` copy ctor, and with a ctor body assignment: 670. FieldType without a copy ctor (trivial copy): esp store gone, but the temp is no longer built in place (`mov eax,5; push eax`), score 286 / 282 bytes differ. Missing piece: a by-value 4-byte class built in place, with no destructor and no EH bookkeeping. |
| `TemplateText` (ECString wrapper built from `const char *`, converts to `const ECString &`) in LoadTemplate | the original's temporary class | A plain ECString temporary: LoadTemplate 343 vs 347 bytes. The exe emits `lea edx,[esp+0x1c]; push edx` before operator=, so the temporary is a class that converts to `const ECString &`. No such real class exists; the only `operator const ECBase::ECString &` in include/ is the `__forceinline` wrapper in MovementAnimController.h:226 (itself a stand-in). |
| `PositionReference` (holds `const Vector4f &`) for CheckReach/InMeleeReach 0x0074d0a0 | by-value position parameter | `Math::Vector4f` by value: C2719 (aligned type as formal parameter). `const Vector4f &` parameters: InMeleeReach load order changes. `Math::VectorUA4f` by value (copy-constructed from the Vector4f): compiles but InMeleeReach is 298 bytes vs 268 and needs reinterpret_casts back to Vector4f. |
