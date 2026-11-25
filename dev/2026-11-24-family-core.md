# Family core/smartdata/other: notes (2026-11-24)

## Class-info idiom (include/Messages/ClassInfo.h)
Each class's StaticClassInfo() is a static function whose only local is the compiler's init guard around a
`static Messages::ClassInfoLink link(&s_classInfo, <parent's StaticClassInfo()>)`; the parent's function is inlined into
the child, so the child carries the parent's guard (and the grandparent's...). The virtual GetClassInfo is either that
function itself (SmartObject 0x004A9C40: StaticClassInfo inlined into it) or a `jmp` to it (CClientExoApp 0x005D94E0 -> 0x005D4A50).
Roots: MessageReceiver::s_classInfo has no guard; MessageObserver's link (guard 0x00C1D1B4) is
SmartData::MessageObserverClassInfo() in SmartData/SmartObject.h (MessageReceiver/MessageObserver declare no
StaticClassInfo: PartyTactics/SaveLoadProxy handler sources test `__if_not_exists(StaticClassInfo)`).
Use: `DAO_DECLARE_CLASS_INFO(Base::StaticClassInfo())` (inline) or `DAO_DECLARE_CLASS_INFO_OUT_OF_LINE()` in the class
and `DAO_IMPLEMENT_CLASS_INFO(Class, Base::StaticClassInfo())` in the source. Matched: 0x005D4A50, 0x005D94E0, 0x004A9C40.
Library names the inlined guards `...::GetClassInfo::s_guard`; they are StaticClassInfo's function-local guards
(demangled `?1??StaticClassInfo@...`), not GetClassInfo's: addr-lib naming gap, name check says "unnamed", not WRONG.

## Attribute.h
- ECString specialization gained GetValueAddress() (0x00403C70 folded; the Stub::GetAddress_0xC callers use it).
- Names for the game-object family: GetAddress_0xC = GetValueAddress, vf24 = NotifyObservers (slot 0x24), SetValue = Set
  (library name `SmartData::Attribute<...>::Set`, last slot). No aliases added: use the real names.
- 21 files moved onto it by scratch script (daocheck MATCH each). ~410 private-view files remain: causes: private
  ECDynArray/ECHashParams/wstring stand-ins in the same file (C2953/C2371), bodies using `lookup.`/Stub idioms,
  CustomStorage/ExternalStorage policies undefined in headers, `Attribute` non-template stand-ins (SmartObject-like).

## Blocked: GameMode in MemberFunctionMessageHandler.h
Replacing `class GameMode {` with `#include "GameMode.h"` breaks 35 RegisterHandler sources that define a private
SmartObject/Attribute (they include the handler header under `#define` tricks): they must be moved onto the real
SmartObject.h first. Reverted; needs those 35 files moved (or the 5 GameMode RegisterHandler files first).
