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

## Not done
CScriptEvent, ScriptVariableTable headers and Phase 3 class consolidation (tools/consolidate_class.py) for the above.
