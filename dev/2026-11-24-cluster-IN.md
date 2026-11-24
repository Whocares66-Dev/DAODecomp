# Cluster IN: the input headers (2026-11-24)

Target: the Input/ and ECInput/ headers the work graph flags dirty carry no stand-ins, and their includers are on the
real types. The work graph flagged two: Input/DeviceStates.h (blocks 9, reach 11) and ECInput/RawInputWin32.h
(blocks 6, reach 7). After this pass no Input/ or ECInput/ header is dirty (work graph: 284 -> 282 dirty).

## The chain

| Header | Before | After |
|---|---|---|
| Input/DeviceStates.h | its own `std::list` (with a `Quad` fallback) and `std::vector` (fields, `s_default`, `insert`) | `DeviceStates : ECBase::ECList<ECInput::Event>`, `ECBase::ECDynArray<ECInput::IRawInput*> rawInputs` (+0x1C) |
| ECInput/RawInputWin32.h | its own `std::vector`, `std::_Tree`, `std::map` | `ECDynArray<unsigned short>` (+0x140), `ECDynArray<Event>` (+0x150), `Map<unsigned int, unsigned int>` (+0x160); the event-sink parameters are `ECDynArray<Event>*` |
| ECBase/ECList.h | no constructor declared | `ECList()` (inline, as the implicit one) and `explicit ECList(T fallback)` (out of line, one COMDAT per T) |

| Includer | Before (master) | Blocker | After |
|---|---|---|---|
| src/Input/DeviceStates.cpp | 3 MATCH, 5 name-only; `#define vector`/`#define ECInput` around the headers, private `Stub::Zero`, `StateGuard`, `InitHelper` | the headers | 7 MATCH, 1 name-only (below) |
| src/Input/RawInputWin32.cpp | 25 MATCH, ctor name-only; local placement `operator new` | the header | 25 MATCH (ctor now MATCH), ClearTypedInput name-only (below) |
| PumpMessages, HoldCursor, ReleaseCursor, SetCursorClientPosition, QueueKeyEvent | MATCH, each with `#define std`/`#define vector`/`#define ECInput` around the headers | the headers' fake std | MATCH, renames gone |
| InitializeInput 0x00402E10 | MATCH | - | MATCH |
| InputMapper::Mapper::Dispatch 0x0087D690 | name-only; private `ECBase::ECDynArray` | DeviceStates.h's fake vector | MATCH on the real ECDynArray |
| Input::IsDown 0x00892340 | name-only; private `ECBase::ECList` | DeviceStates.h | MATCH on the real ECList<unsigned int> and ECDynArray |
| Input::IntValue 0x008924F0 | name-only; a fake `std::list<unsigned int>` specialization | DeviceStates.h | MATCH (`front` declared out of line, 0x00697BF0) |
| Input::Input::FloatValue 0x008925B0 | name-only; same | DeviceStates.h | MATCH |

## Settled from the exe

- **Input::DeviceStates** (0x2C; the static `s_instance` 0x00C1D1C0, the next static `s_guard` at 0x00C1D1EC):
  - the base is the engine list of input events, `ECBase::ECList<ECInput::Event>`: its constructor 0x0087DAC0
    (thiscall, the 16-byte fallback Event by value, `ret 0x10`) is `_Buynode` 0x0087D9C0, head at +4 (0x0087DAD0),
    the fallback at +0xC..+0x18 (0x0087DAD7..0x0087DAE4), size 0 at +8 (0x0087DAE7). DeviceStates' constructor
    0x0087DD00 passes it a default-built Event (0x0087DD2E call 0x008A30B0, the folded `Event::Event()`).
  - `rawInputs` +0x1C: 0x0087DD57 `lea ecx,[esi+0x1C]`; 0x0087DD62 call `ECDynArray<unsigned int>(unsigned)` 0x0040D610
    (one body for 4-byte elements).
  - the destructor 0x0087DB00 deletes each device through its virtual deleting destructor, then the array's
    out-of-line destructor (0x0046C760, the _Tidy fold) and the list's (0x005744E0).
- **AddRawInputDevice 0x0087DC50**: the new device and the value `InsertAt` (0x0087DBD0) takes by address share one
  stack slot. Only a by-value parameter of an inline helper gives that (a named local or a converted temporary gets a
  second slot): `InsertDevice(rawInputs, new RawInputWin32(), index)`.
- **RawInputWin32**'s containers are ECDynArrays (constructors 0x0087EB60 `<unsigned short>` and 0x0086E860, the
  folded 16-byte-element body, `ReserveIfAboveSize` 0x0087EA20) and the engine Map (`structs.csv` row).
- **EmitKeyReleases/EmitKeyPresses 0x0087F210/0x0087F2A0** match with the file's existing inline `AppendEvent` helper
  (a `const Event&` parameter): a direct `push_back(Event(...))` puts `this` in ebx instead of ebp.

## Left (outside this cluster's headers)

- **Input::Input** (0x4C, `Input::Get` 0x00891C30 `push 0x4C`): `bindings` ECDynArray<Input::Binding> at +0 (0x00891BEC
  call 0x008918E0) and a hash map at +0x10 (0x00891C09, constructor 0x00891B40) with a BindingList default built by
  0x004C5C60. About 20 files (Input::Bind, AxisPair, IsKeyValidForBinding, the GroupedInputMappings files, ...) carry
  private Input views; IsDown/IntValue/FloatValue keep theirs (and IsDown its `#define Input InputHeader`, the
  class/namespace clash below, plus its own `_Tree_iterator`/`pair` and `stdext::hash_map` stand-ins). That is the
  Input class cluster.
- **InputMapper::Mapper**: Dispatch and CollectMessages carry private Mapper views with a fake `std::map`
  (KeyWord's `operator<` takes a pointer). The InputMapper cluster.
- **SetMappingValue 0x0087D5A0 and GroupedInputMappings::HandleRawInput 0x00894ED0** wrap InputWord.h in renames;
  InputWord.h isn't flagged.
- RawInputWin32.cpp still declares its own `Stub`, `CClientOptions`, `Window` and `EclipseGame` views.

## Names (for addr-lib, through the coordinator)

1. 0x0087DAC0 `Input::DeviceStates::InitEvents` is `ECBase::ECList<ECInput::Event>::ECList(ECInput::Event)`, the base
   constructor (DeviceStates' own constructor calls it before anything else, with a by-value Event).
2. 0x0087D9C0 `std::list<Elem16>::_Buyheadnode` is `std::list<ECInput::Event>::_Buynode` (VC8's head-node maker,
   called by the list's constructor). 1 and 2 are all the ECList constructor fails on (0 bytes differ).
3. 0x0087ECA0 `std::vector<unsigned short>::_Tidy` is `ECBase::ECDynArray<unsigned short>::Clear(bool)` (byte argument;
   erase then free, or resize(0); `ret 4`: the shape of ECDynArray<unsigned int>::Clear 0x00634F20); 0x0087ED60
   `std::vector<ECInput::Event>::_Tidy` is `ECDynArray<ECInput::Event>::Clear`. ClearTypedInput 0x0087EE60 fails only on
   these (0 bytes differ).
4. Consistency: the library names Input::Input (0x00891BC0), Input::Get, Input::IsDown and Input::IntValue with one
   `Input`, but 0x008925B0 as `Input::Input::FloatValue`; a namespace `Input` exists (Input::DeviceStates,
   Input::StateAnswer), so the class is `Input::Input` and the four want that prefix. For the Input cluster.

## Measured

147 files (the whole reach of DeviceStates.h, RawInputWin32.h and ECList.h, plus every changed file), against an
export of master ce77da4e3 checked the same way (scratch/in/measure.py): MATCH 280 -> 288 of 298; 10 better, 2 worse
(names 1-3 above, bytes identical), nothing newly failing to compile, no stand-ins added.
