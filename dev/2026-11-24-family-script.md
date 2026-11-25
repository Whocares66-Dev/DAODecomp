# 2026-11-24 family `script`: class headers and file moves

## Real headers written
- `include/CVirtualMachine.h` (0x198C, layout from structs.csv; every stack accessor the commands call; +0 is the
  ScriptVariableNames table the folded getter 0x004621C0 reads). StackPopVector returns int (callers test it; the
  defining file matches with `return ok`). StackPopObject/StackPopInteger take `int*`; StackPopEngineStructure takes
  `void**`, StackPushEngineStructure `void*`; strings are ECString.
- `include/CVirtualMachineCommands.h` (0x10, base CVirtualMachineCmdImplementer; game command implementer, vftable 0xB0030C).
- `include/ScriptCommand.h`: `ScriptCommand : CVirtualMachineCommands`, 596 handlers `int X(int commandId, int argumentCount)`
  plus PopEquipSlotAndWeaponSet. Fields used by handlers are the base's selfValid (+4) and selfId (+8).
- `include/ClientScriptCommand.h`: `ClientScriptCommand : CClientVirtualMachineCommands`, 146 handlers.
- CVirtualMachineStack.h gained the out-of-line constructor and an inline destructor calling Clear (needed by the VM's
  constructor/destructor bytes).

## Naming (for the library, evidence in the files)
- The library names the handlers `ScriptCommand::*` / `ClientScriptCommand::*`; the `this` they run on is the command
  implementer (CVirtualMachineCommands / CClientVirtualMachineCommands). Headers keep the library's class names as
  derived classes so the names agree.
- Case: ScriptCommand::IGNORESTRING / STRINGTOINT etc. were defined upper case in files while the library says IgnoreString,
  StringToInt, GetEffectValue... (fixed in the moved files).

## Files
Moved off private CVirtualMachine/ScriptCommand/ClientScriptCommand copies by scripted passes (scratch tooling not
committed). Left on private copies (cause): ScriptCommand::GETITEMVFXS and SETMAXINVENTORYSIZE (static __stdcall, not
members), VectorBackOrDefault (not a handler), InitializeCommands (takes handler addresses as `static void`), files
with private std containers/std::wstring contents that still conflict (SUBSTRING, INSERTSTRING, GETSTRINGLENGTH,
GETRESREF, SETFOLLOWERSTATE, HANDLEEVENT, TAKESCREENSHOT, SETLOCATION, GETSINGLENEARESTOBJECTBYTAG...), and the 17
files that did not MATCH before this work.

## Second round
- `include/ScriptVariableTable.h` (ScriptVariable 0x14 bytes: key, type +8, value +0xC, flag +0x10; table 0xD4 with
  byType[13] and the ScriptVariableNames pointer at +0xD0): 48 of 90 files moved. Library inconsistency: CreateVariable and
  CopyFrom are named `ScriptVarTable::`, the rest `ScriptVariableTable::`; the ForScript_* accessors are defined in some
  files as `ScriptBackend::`.
- `include/CScriptEvent.h` (0x50, base CDataArrays; vftable 0x00B0F12C is dtor + CDataArrays::Equals/NotEquals, so
  CScriptEvent::Equals 0x0069BBA0 is non-virtual): 58 of 123 files moved.
- CVirtualMachine: GETCURRENTSCRIPTNAME (both), EXIT, the 14 own function files and the stack-class files now use the real
  header. Open functions of the class: RunScriptChunk 0x00A301B0 (about 7000 bytes, not decompiled) and StackPeekString
  0x00A2D1E0 (best 45 points: the original computes `-1 - depth` in esi before the index; every spelling tried folds it).
  `consolidate_class.py CVirtualMachine` refuses ("class has outstanding work") because of these two.
- Left, causes: private `std::vector`/`ECDynArray`/`Resources`/`ECMemory`/`std::wstring` copies in about 30 command files
  (ISLOCATIONSAFE, SETATMOSPHERE, SETLOCATION, TAKESCREENSHOT, GetCreatureManaOrStamina, SUBSTRING...), INSERTSTRING
  (6 bytes of register allocation off with the real `PoolString::insert` specialization), and CScriptEvent/ScriptVariableTable
  callers whose private neighbours (CGameEvent, Stub, CCParty...) disagree with the real types.
