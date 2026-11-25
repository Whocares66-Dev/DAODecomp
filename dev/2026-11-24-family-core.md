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

## SmartData::Attribute conversion (second core agent)
- ObserverNotification has no constructor body: Observable's inline constructor stores `observers` once; the exe's Attribute
  constructors store observers=0 before the ObserverNotification vftable (0x00403280). Measured over 675 files: 0 regressions.
- Constructor exception specs: scalar and pointer value types construct nothrow (call sites in e.g. ScaleformManager 0x00517790
  keep no unwinding state around the call), arrays and strings can throw. Primary template keeps `throw()`; a partial
  specialization for ECDynArray<E> (members in the DAO_SMARTDATA_ATTRIBUTE_SLOTS macro) and the ECString specialization do not.
- Constructors: `Attribute(T const&) : InternalStorage<T>(v)` (value form) or the copy form `: InternalStorage<T>(other.value)`
  (reads the source's +0xC); the form is whichever matches. 74 + 12 files converted, dtors 44 (`template<> ...::~Attribute() {}`,
  they keep the `inline IAttribute::~IAttribute() {}` and the vector `_Tidy` declaration in the file).
- Left on private views: dtor files that carry `namespace std` vector specializations for Attribute elements; files using
  `CustomStorage` (float attributes with getter/setter functors: layout is two functor pointers at +0xC/+0x10 after
  ObserverNotification, not yet in a header); non-constructor members using Stub idioms; the IndexedPointerMemberLookup
  GetMemberName files (~50; library names carry the array type, to be moved by template specialization).
- Scripts: scratch/conv2.py (ctor/dtor), scratch/conv3.py (lookups), scratch/measure.py (reach measurement vs a git archive).

## Lookup policies and storage (headers, measured over 826-827 files, 0 regressions each)
- CustomStorage<T>: getter/setter functor pointers (+0xC/+0x10); ctor 0x00735950, Get 0x007359F0, Set 0x00735A00 (Set returns the
  attribute, notifies through the folded Stub::TailCallVirtual_0xC 0x00868040) MATCH on the real header. GetterFunctor/SetterFunctor
  moved to CustomPolicyHelpers/Functors.h.
- NamedMemberLookup<Table>: FindMember 0x004072F0, GetMemberName 0x00407350 MATCH with the real ECHashMap (s_memberNames).
- IndexedPointerMemberLookup<A>: GetMemberName (0x006249F0 shape), GetMemberId 0x007268E0; ExplicitObjectIDMemberLookup,
  ObjectIDArrayMemberLookup (global namespace in the header, as the exe's name has it): GetMemberName 0x005D6400/0x00631990. MATCH.
- Open: IndexedMemberLookup member (static stdcall, same body, header declared, unchecked); ObjectIDMemberLookup; ExternalStorage
  users; the dtor files that carry `namespace std` vector specializations; SmartObject sweeps and the remaining classes of core/other
  (not reached: time went into measuring Attribute.h's 827-file reach, ~12 min a run).
