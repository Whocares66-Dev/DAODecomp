# Cluster GAS (2026-11-24): the GAS root headers

Off master c00bb34ea. include/gfx is untouched. Result: one root header finished (GASValueProperty.h, with both of
its users); the other root GAS headers are not forwardable as they stand, and each needs the game's own class text
first. Evidence below.

## Header table

| Header | Before | After |
|---|---|---|
| GASValueProperty.h | stand-in (`GASValue { int data[3]; FUN_00980E00 }`, ctor `(int*, int*)`) | forwards to the SDK's `GASValueProperty` (gfx/GFxValue.h) behind GFxLoaderLayer.h; 0x00982E60 MATCH on `(const GASFunctionRef&, const GASFunctionRef&)`, GetterMethod/SetterMethod; 0x00982ED0 is the SDK's `GASValue::GASValue(getter, setter)` out of line (type PROPERTY, `new GASValueProperty`), MATCH, the unit's private `GASValueHolder` is gone |
| GASActionBuffer.h | stand-in `unk10..unk24` | unchanged. The SDK class has the game's layout (pBufferData +0x10, Dictionary garray_cc +0x14..0x1C, empty string +0x20, DeclDictProcessedAt = -1 at +0x24); the constructor is inline in the SDK class, and the exe has it as an out-of-line function 0x00937660 whose inner calls (GetBuiltin, garray_cc ctor) are inlined. Tried `// FUNCTION: 0x00937660 GASActionBuffer::GASActionBuffer` plus `#pragma inline_depth(0)` before or after the includes: score 32 and 75 (inline_depth(0) also un-inlines GetBuiltin/garray_cc). No form found that emits the SDK's in-class constructor out of line with the inner calls inlined |
| GASFnCall.h | stand-in `unk04..unk20` | unchanged. SDK layout is the game's (Result +4, ThisPtr +8, ThisFunctionRef +0xC, Env +0x18, NArgs +0x1C, FirstArgBottomIndex +0x20). Probe on gfx/GFxValue.h (scratch): 0x00931680 MATCH on the SDK constructor `(GASValue*, GASObjectInterface*, GASEnvironment*, int, int)`. 0x009316C0 differs: the game takes the function branch for value types 8 and 11 (`cmp al,8 / cmp al,0xb`), the SDK's `IsFunction()` tests one type. A root GASFnCall.h therefore has to carry the game's second constructor; both in-class constructors cannot be redefined |
| GASLocalFrame.h | stand-in | unchanged. Game's object is 0x4C bytes (ctor zeroes +0x10..+0x2C, byte stores at +0x2C and +0x3C); the SDK's (Variables, PrevFrame, SuperThis, LocallyDeclaredFuncs) is 0x20. Different version: needs a root class |
| GASEnvironment.h | stand-in | unchanged. SDK's `LocalFrames` is at +0xB8, the game's at +0xD8 (0x20 more: the paged stacks and `state`/`stack` members are a different version) |
| GASGlobalContext.h | stand-in | unchanged (game fields at +0x270, +0x274, +0x278, +0x290, +0x298; not compared with the SDK's) |
| GASObjectInterface.h | stand-in (`vf1..vf22`) | unchanged: reach 225 units, each rewritten on SDK members |
| GASExecuteTag.h / GASDoAction.h / GASDoInitAction.h | stand-ins (`vf08`, `vf18`) | unchanged: the SDK's GASExecuteTag sits in gfx/GFxMovieDef.h (vftable Execute, ExecuteWithPriority, ExecuteState, ExecuteStateReverse, IsRemoveTag, IsActionTag, IsInitImportActionsTag) with the same eight slots; not moved because the SDK header drags in GFxMovieDef.h's GFxLoadStates, which the game's differs from (SR4 notes) |

## Why the rest is not a header switch

The stand-in headers are small; what makes them hard is that ~450 units each use private views of GASValue
(`Value`/`GASValue` with `FUN_00983360` etc. as members), `Args`, and `Interface` instead of the header's classes
(for example 0x00920B20 declares its own `Args`, `Value`, `Interface`). Those private views must be re-expressed on the
SDK's GASFnCall / GASValue / GASObjectInterface one unit at a time, each checked to match with the SDK's inline
members. The game's GASEnvironment, GASLocalFrame and the GASFnCall second constructor are not the SDK text, so
they need root classes in a shared-guard scheme like SR4's (the SDK's `GFxAction.h` holds GASLocalFrame,
GASEnvironment, GASGlobalContext and the paged stack in one file: one root replacement for all of them).

## Measurement

Reach of the changed header: GASValueProperty.cpp, 0x00982ED0 (the only includers). Both compiled here; master had
GASValueProperty.cpp 3/3 functions ok and 0x00982ED0 MATCH. Branch: both MATCH. Lost 0, worse 0, no-compile 0.
Stand-ins removed: GASValueProperty.h's GASValue and constructor, 0x00982ED0's private GASValueHolder. Added: 0.

## Names for the coordinator

None with an exe instruction that places them alone. SDK-form matches only (notes, not for the library):
0x00982ED0 `GASValue::GASValue(const GASFunctionRef&, const GASFunctionRef&)` (SDK member; its body stores type 9 and
constructs a 0x28-byte GASValueProperty through 0x00982E60); 0x00980E00 reads as `GASFunctionRefBase::Init`.
