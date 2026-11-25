# Cluster HG: ActionScript (GAS) and Scaleform root headers (2026-11-24)

Off master 91c292091. Measurement: scratch/hg/measure.py (units reaching a changed header plus every
ThirdParty_Scaleform *_unit.cpp and changed file, 8 jobs, master exported with git archive checked the same way).
Group 1 (11 units): 105/105 MATCH both sides. Group 2 (63 units): 560/561 both sides, nothing lost or worse, no new
no-compile. No stand-ins added.

## Done

| Header | What |
|---|---|
| GFxTextHTMLImageTagDesc.h | the struct moved out of gfx/Text/GFxTextCore.h into gfx/Text/GFxTextHTMLImageTagDesc.h (GFxTextCore.h includes it); the root header forwards to it; the unit's constructor 0x00985990 is the real member init list, `GFxTextHTMLImageTagDesc() throw()` under GFXTEXTHTMLIMAGETAGDESC_OUT_OF_LINE (the throw() is what removes the unwind table the original does not have: GFxString::GFxString is a nothrow function) |
| EclipseGFxExternalInterface.h | includes GFxLoaderLayer.h and gfx/GFxPlayer.h; Callback has the real signature (movie view, method name, args, count) |
| GFxMovieView.h | forwards to gfx/GFxPlayer.h (GFxMovie, GFxMovieView with all slots); the three ScaleformManager units still MATCH |
| GFxImageResourceCreator.h | forwards to gfx/GFxLoadProcess.h; CreateResource 0x0091E4B0 and CreateImageResourceData 0x0091E5B0 (a function-local static creator, `if (pimage) return GFxResourceData(&creator, pimage); return GFxResourceData();`) MATCH on it |
| GFxResourceData/DataInterface.h (not on the list, required) | forwards to gfx/GFxResourceHandle.h; DataInterface::AddRef 0x009CED30 / Release 0x0095EB50 are the out-of-line virtuals (GFXRESOURCEDATA_OUT_OF_LINE); the key/creator units (0x00917AE0, 0x0097AEE0, 0x009CE2C0, GFxMovieDefImplKey) build the real GFxResourceData by an explicit constructor call on the result slot (a by-value return or placement new adds an unwind table the original lacks) |

Also adapted to the real DataInterface: GFxFontResourceCreator.h, GFxGradientImageResourceCreator.h (their `vf0C`
is `CreateResource(DataHandle, GFxResourceBindData*, GFxLoadStates*) const`; bodies unchanged).

## Left, with causes

- **GASObjectInterface.h (225 units), GASEnvironment.h (68), GASGlobalContext.h (58), GASFnCall.h (43), GASLocalFrame.h**: the
  includers are the ActionScript interpreter's one-function units (0x0092xxxx-0x0093Bxxx, 0x0096-0x0098), each of
  which defines its own GFxCharacter / GASObject / GASValue / State next to the root header, and 0x00981B70 is a
  ~150-line pad-based function (the whole `GASAsFunctionObject::Call`). One definition needs those units rewritten on
  the real classes. The gfx classes also differ from the exe, so settle them first: GASLocalFrame is 0x4C in the exe
  (GRefCountBase 0x10, container 0xC at +0x10, entry 0x10 at +0x1C, two GASValue-size slots at +0x2C/+0x3C) against
  0x20 in gfx/GFxAction.h; GASEnvironment's LocalFrames is at +0xD8 (gfx +0xB8) and GFxSprite's layout depends on
  GASEnvironment's size (the sprite flag the SetBackgroundColor tag reads is at sprite+0x1A8). GASExecuteTag's nine
  slots match gfx exactly (NoOp_4 = Execute, vf08 = ExecuteWithPriority, vf0C = ExecuteState, vf10 =
  ExecuteStateReverse, vf14/vf18/vf1C = IsRemoveTag/IsActionTag/IsInitImportActionsTag, vfunction9 =
  GetPlaceObject2_DepthId), so GFxPlaceObject2/GFxRemoveObject2/GFxSetBackgroundColor/GFxInitImportActions follow
  once the GAS layouts are right. This is one fork of its own (correct gfx/GFxAction.h GASLocalFrame, GASEnvironment,
  GASGlobalContext, GASObjectInterface slots, then convert the interpreter units into GFxAction_unit.cpp form).
- **GASKeyAsObject/KeyListener.h, GFxCSSFileLoaderAndParserImpl.h**: private GASObject (GRefCountBaseImpl + GASObjectInterface +
  pad18[6]) on the same GASObjectInterface blocker; the gfx GASObject has the same 0x30 size shape (Members, ResolveHandler,
  pWatchpoints, two flags), so they should move with the GAS fork.
- **GFxPlaceObject2.h, GFxRemoveObject2.h, GFxSetBackgroundColor.h, GFxInitImportActions.h**: gfx/GFxMovieDef.h has the classes; their
  units use private Context/Data/GFxMovieRoot/Value stand-ins and need real GFxSprite (GAS blocker above) and
  GFxLoadProcess::AllocTag/AddExecuteTag (loader, off limits).
- **GFxTask.h, GFxLoadQueueEntryMT_LoadVars.h, GFxLoadQueueEntryMT_LoadXML.h, GFxMovieBindProcess.h, GFxMovieImageLoadTask.h**: one
  chain with GFxLoaderTask.h, GFxLoadCSSTask.h, GFxLoadVarsTask.h, GFxLoadXMLTask.h and GFxLoadStates: five root headers
  each define their own GFxTask (the root GFxTask.h also carries the members of its subclasses: the three
  GFxTask::FUN_0094DFB0/0094F640/0094F9B0 are destructors of GFxLoadXMLTask/GFxLoadVarsTask/GFxLoadCSSTask), and
  GFxLoadQueueEntryMT_LoadVars/LoadXML also define GFxMovie, GFxMovieView, GFxMovieRoot, GFxMovieDefImpl (GFxMovieView.h now
  is the real class, so the two headers can drop theirs once their tasks sit on the real GFxTask with gfx/GFxTaskManager.h's
  Execute/OnAbandon in slots 1/2). Needs the loader layer's GFxLoadStates (HS2).
- **GFxFontData.h, GFxFontDataCompactedSwf.h, GFxFontResourceCreator.h, GFxConstShapeCharacterDef.h**: GFxFont/GFxFontResource are HS2's;
  the creator's Font/Node/Context are pad views of GFxFont and the load context. GFxConstShapeCharacterDef is not in gfx
  under that name: the exe's class embeds a polymorphic GFxConstShapeWithStyles at +0x10 (its own vftable), which
  gfx's GFxConstShapeWithStylesDef hierarchy (one inheritance chain) does not model; settle the base layout first.
- **GASObjectInterface/MemberVisitor.h, GFxTextDocView/DocumentText.h**: the work graph reports them clean (no stand-in text, no shared
  class copy); nothing to change in them.

## Follow-up

1. Header switches removed. DataInterface::AddRef 0x009CED30 and Release 0x0095EB50 are the header's inline virtuals,
   emitted as COMDATs through GFxImageResourceCreator's vftable (annotated by name in GFxImageResourceCreator.cpp;
   their own units are gone). GFxTextHTMLImageTagDesc's constructor 0x00985990 is the header's in-class definition
   emitted by a non-inlined use (`#pragma inline_depth(0)` around a `new`), with the Scaleform unit flags instead of
   throw(). Measured against origin/master c4fda8d24, 64 units: 561/562 against 555/556 (master has 5 no-compile
   units from the loader restructure); nothing lost or worse. The includes of the removed GFxLoaderLayer.h are gone
   from my headers.
2. The GAS layout work was not started beyond analysis. Facts for whoever takes it: the exe's GASEnvironment is vptr,
   Stack (0x20 bytes, ctor 0x0096B440) at +8, GlobalRegister[4] at +0x28, LocalRegister array at +0x68, Target +0x74,
   string-context pointer +0x78, version byte +0x7C, flag +0x80, a 0x1C-byte hash at +0x84 (ctor 0x0096B4F0, dtor
   0x0096BCD0), zero word +0xA4, two 12-byte arrays at +0xA8 and +0xB4, a GASValue of type 10 at +0xC0, volatile
   int +0xD0, byte +0xD4, LocalFrames array at +0xD8. GASLocalFrame (0x4C): GRefCountBase, a 12-byte container
   (word, GPtr, word; dtor 0x00924F90) at +0x10, a 16-byte entry (dtor 0x0099E960) at +0x1C, two GASValue slots at
   +0x2C and +0x3C (the call copies arguments 0 and 1 into them). This is a different Scaleform version from
   gfx/GFxAction.h's (no CallStack paged stack, no PrevFrame/SuperThis), so that text needs a per-member rewrite and
   GFxAction_unit.cpp's unmatched text around lines 4800-5100 and 5699 follows. The task chain
   (GFxTask::FUN_0094DFB0 = GFxLoadVarsTask destructor, FUN_0094F9B0 = GFxLoadXMLTask/GFxLoadCSSTask destructor,
   FUN_0094F640 = a task with a GFxResource at +0x2C) needs GFxLoadStates' BuildURL/OpenFile (0x0091DDC0 /
   0x0091DD20) declared and the real GFxMovieRoot (the queue entries read root->unk28->unk14 and call 0x0094E4C0 and
   0x00955E30).

## HG3 (blocked at start)

HG3 needs HG2's gfx/GFxAction.h (GASLocalFrame 0x4C, GASEnvironment 0xE4) as its base. At origin/master d4ee5c55e that work is
not there: gfx GASLocalFrame is still the 0x20-byte one (Variables, PrevFrame, SuperThis, LocallyDeclaredFuncs) and the
HG2 notes section is absent. HG2 sits on branch worktree-agent-aef339bd143874227 (commits e32efd47d, dcaadb06e), not yet on
master. No conversion was started: converting the units (starting with 0x00981B70, which reads GASLocalFrame container/entry/
a/b by offset) onto layouts that are about to change would be redone. Baseline: 0x00981B70 MATCHes under the current
private-copy headers. Restart HG3 once HG2 is merged.
## HG2 (2026-11-24): ActionScript class layer, first slice

Measured with scratch/hg2/measure.py: every unit reaching a changed gfx header (25) plus the changed files, 10 jobs,
against HEAD 307be16db exported with git archive. No MATCH lost, no new no-compile, 4 addresses moved between files.

Done (gfx/ is now the one definition for these, matching the exe):
- GASLocalFrame (0x4C): Variables +0x10, GPtr PrevFrame +0x14, SuperThis +0x18 (0x00938D10 stores 0 there at its end),
  LocallyDeclaredFuncs +0x1C as `ghash_set<GASFunctionObject*>` (12-byte entries, hash of the pointer's four bytes),
  three words +0x20..+0x28 (copies of the call's Env, NArgs, FirstArgBottomIndex: 0x00981B70 stores args+0x18/0x1C/0x20 there),
  two GASValue at +0x2C and +0x3C. (The earlier note "no PrevFrame/SuperThis" was wrong: +0x14 is a released pointer,
  +0x18 is cleared by 0x00938D10.) Destructor 0x00938F40 and GASEnvironment::CreateNewLocalFrame 0x00939360 MATCH in
  GFxAction_unit.cpp (the root GASLocalFrame.cpp is removed; its two functions live there now).
- GASEnvironment (0xE4): no `Variables` member (the CallStack paged stack is at +0x84 right after IsInvalidTarget at +0x80),
  RecursionGuards +0xA8 is `garray<ghash_uncached<const void*, RecursionDescr>>` (16-byte entries), `garray<GASUnknown_00934B50>`
  (12-byte elements, only the third word cleared) at +0xB4, a GASValue constructed UNSET at +0xC0, volatile int +0xD0,
  char +0xD4, LocalFrames +0xD8. Constructor 0x0096C750 and destructor 0x0096C7F0 MATCH in GFxAction_unit.cpp (out of line
  now, virtual destructor, virtual IsVerboseActionErrors). GFxSprite_unit.cpp and GFxAction_unit.cpp no longer call the
  removed env GetMember/SetMember/DeleteMember/VisitMembers; ForceReleaseLocalFrames walks LocalFrames (no exe evidence).
- GASValue::IsFunction is `Type == FUNCTION || Type == FUNCTION_11` (0x00938D10 and the GASFnCall constructor test types 8 and 11).

Left, with causes:
- **GFxSprite size/offsets**: the sprite flag read by GFxSetBackgroundColor (`if (!sprite[0x6A])`, +0x1A8) is Level; with the env
  at 0xE4 the gfx sprite puts Level at +0x1A4, so one 4-byte member is missing before ASEnvironment (gfx env offset 0xC0, the
  exe needs 0xC4 if the env is as mapped). Not settled: needs the sprite constructor/destructor from the exe.
- **GASEnvironment::IsVerboseActionErrors 0x00930CF0** in gfx differs by one byte: GFxMovieRoot::SuppressActionErrors is at
  +0xE8 in the exe, +0xCC in gfx/GFxPlayerImpl.h (the movie root layout is a separate job). The root GASEnvironment.cpp keeps it.
- **GASGlobalContext**: the exe's GASStringBuiltinManager base is 0x260 bytes (members m270.. start at +0x270), gfx's is 0x240:
  eight more builtin strings (GASBuiltinConst_Count_ 139 against 131 if StringManager is the same size). Their positions in the
  enum decide every GASBuiltin_ constant the one-function units pass, so the table must be read from the exe first. The
  destructor 0x00939530 order (m298 StandardMemberMap, +0x294 GFxExtensions, +0x290 pGlobal, +0x278, +0x274, +0x270) fits
  gfx's members plus three more hash members and 0x14 unknown bytes at +0x27C.
- **GASLocalFrame::ReleaseFramesForLocalFuncs 0x00938D10** is within a few instructions (type test, `get` on the set returns a
  pointer into the entry at +4 in the exe); left without an annotation.
- **Root headers (GASLocalFrame.h, GASEnvironment.h, GASGlobalContext.h, GASFnCall.h, GASObjectInterface.h) are still
  separate definitions**: about 300 one-function units include them and each defines private GASValue/GASObject/State/Value/
  Entry next to them, so forwarding a root header to gfx breaks every includer at once. They convert only unit by unit onto the
  real classes (GASObject must match the exe first: private copies show members up to +0x48 on some, gfx's GASObject is 0x30).
  No unit was converted in this slice; 0x00981B70 (pad-based `GASAsFunctionObject::Call`, includes GASLocalFrame.h) is the
  first one to do, then the GASEnvironment.h users.
- GASExecuteTag subclasses and the GFxTask chain: not started.

HG3 update (after HG2 merged): 0x00981B70 is not a convert-in-place unit. The exe's function is
`GASAsFunctionObject::Call(Args*, Ref*, const char* methodName)` on a class with its own members (ByteCode*/action buffer at +0x3C,
start/length +0x4C/+0x50, parameter array at +0x54/+0x58, Function2 flags +0x5C.., ExecType, register count), reading the
environment's members by offset (+0x68 locals, +0x74 target, +0x78 string context with builtin strings at +0xE0/+0xE4/+0xF0/
+0xFC/+0x100/+0x104, +0x290 global object, frames at +0xD8) and building GASSuperObject/GASArrayObject (0x48 bytes) itself. gfx has
GASAsFunctionDef::Invoke(const GASFnCall&, GASLocalFrame*, GASEnvironment*) with a different split (the Scaleform version differs:
the environment's members are protected, the function object and the 0x48-byte GASObject do not exist in gfx). Converting it, and
the ~300 units that share its private GASValue/State/Interface copies, first needs gfx classes for the exe's GASFunctionObject /
GASAsFunctionObject / GASObject (0x48) / GASFnCall (0x24) / builtin table (0x260) written from their constructors; none of that was
started. No file changed beyond notes.

HG3 prerequisite findings (class by class)
- GASObject: gfx's is 0x30 with GASObjectInterface (vptr + pProto, 8 bytes) at +0x10 after a 0x10 GRefCountBase, matching the exe's two
  vftables (GASObject::vftable 0xB49B4C, vftable_at_10 0xB49AEC). The 0x48 in the private copies is GASArrayObject (0x30 + 0x18), not
  a bigger GASObject: no discrepancy found there.
- GASObjectInterface does differ: the exe's vftable (0xB4F704) has 23 slots (0x00..0x58), gfx's has 20. Exe: slot 0 dtor, 1 ReturnZero_4
  (GetTextValue(env)), 2 ReturnZero (GetObjectType), 3..13 pure (11 slots), 14 = 0x0099ADD0 (non-pure), 15 pure, 16 = 0x009203E0, 17/18
  ReturnFalse, 19 NoOp_12, 20 ReturnFalse_12, 21 ReturnFalse_16, 22 = 0x00A1C470. gfx's slot order (SetMember..GetMemberRaw, ToFunction,
  Set__proto__, Get__constructor__, IsSuper, AddInterface, InstanceOf, Watch, Unwatch) does not line up with that by count, so every
  gfx GAS class that derives from it (GASObject, GASFunctionObject, GASCFunctionObject, GASArrayObject, the prototypes) is on a
  different slot map than the game's. Fixing it changes the vtable of every gfx GAS unit already matched: it needs the slot
  semantics read from each override (GASObject vftable 0xB49B4C) and a measurement over all gfx GAS units, not a header edit.
  Dump helper: scratch/vt.py-style read of a vftable through tools/coff.py Pe.read plus the address library names.
- GASFunctionObject/GASAsFunctionObject (exe vftables 0xB4EBFC / 0xB4ED3C, adjustor at +0x10) and the exe's Call(Args*, Ref*, const char*)
  have no gfx counterpart (gfx has GASAsFunctionDef::Invoke); not started.
- GASFnCall 0x24, builtin table 0x260, GFxSprite +0x1A8, SuppressActionErrors +0xE8: not started.

HG3 slot map (read from the exe vftables and the matched FUN_ units; gfx names where the behaviour agrees)
- GASObject primary vtable (0xB49B4C) = gfx's GASObject virtuals exactly: 0 dtor, 1 SetValue(env, value) [NoOp_8], 2 GetValue [0x99AE00 writes
  type 0], 3 DoesImplement [0x920690, this==p2], 4/5 GetASCharacter const/non-const [ReturnZero]. No change needed.
- GASObjectInterface (0xB4F704), 23 slots, game order: 0 dtor, 1 GetTextValue, 2 GetObjectType, 3 SetMember(env, GASValue name, ...) [0x99AE10,
  converts the name with GASValue::ToString and calls slot 4], 4 SetMember(env, GASString,...) [0x99D7D0], 5 GetMember(env, GASValue name, val*)
  [0x99AE60 -> slot 6], 6 GetMember(GASString) [0x9C7860 in the tables], 7 FindMember [0x99D240], 8 DeleteMember [0x99CD30], 9 SetMemberFlags
  [0x99D290], 10 VisitMembers [0x99BE70], 11 HasMember [0x99C840], 12 SetMemberRaw [0x99D040], 13 GetMemberRaw [0x99C5A0], 14 ToFunction
  [0x99ADD0], 15 Set__proto__ [0x920440], 16 Get__constructor__ [0x9203E0], 17 IsSuper, 18 a second no-argument bool (named IsBuiltinPrototype),
  19 AddInterface [NoOp_12], 20 InstanceOf [0x99B640, ReturnFalse_12 in the base], 21 Watch [0x99DC90], 22 Unwatch [0x99D320].
  gfx/GFxObject.h now has this order (the three added virtuals); 132 units that include gfx/ headers: 679/682 before and after, nothing moved
  (scratch/t/measure.py). Signature differences left: the game's Set__proto__ and Get__constructor__ take the environment, gfx's take the
  string context; the game's Get__constructor__ writes a GASValue.
- GASFunctionObject / GASAsFunctionObject: the game's GASFunctionObject is abstract with the function-definition virtuals merged in
  (slot 6 = GetEnvironment(fn, GPtr<character>*), slot 7 = 0x981B70 = Invoke(fn, GASLocalFrame*, const char* methodName), 8 IsCFunction-like
  ReturnFalse, 9 ReturnFalse_4 ...), and GASAsFunctionObject carries the as-definition members itself (+0x3C action buffer, +0x40 with stack,
  +0x4C/+0x50 start/length, +0x54/+0x58 arguments, flags +0x68, ExecType +0x6A, register count +0x6B). gfx instead has GASFunctionObject holding a
  GASFunctionDef* Def with GASAsFunctionDef::Invoke. Reconciling means a GASAsFunctionObject class in gfx on the game's layout plus changing
  the ~6000 lines of unmatched text in GFxAction_unit.cpp that go through Def: not done.
- Not started: GASFnCall 0x24, the 0x260 builtin table, GFxSprite +0x1A8, SuppressActionErrors +0xE8, the unit conversions.

HG3 function-object layouts from the exe (read from the matched constructors/destructors; nothing in gfx/ changed for them yet)
- GASFunctionObject is abstract and adds no members: size 0x30 (a GASObject), destructor 0x981810 is GASObject's. Added virtuals, game order
  (primary vtable 0xB4EBFC, slots after GASObject's six): 6 GetEnvironment(fn, GPtr<character>*) pure, 7 Invoke(fn, GASLocalFrame*, const char* methodName) pure
  (0x981B70 for the as-function), 8 IsNull pure (CFunction 0x9206B0, As ReturnFalse), 9 operator==(const GASFunctionObject&) pure (CFunction 0x980B70, As
  ReturnFalse_4), 10 IsCFunction (default ReturnFalse), 11 IsAsFunction (default ReturnFalse), 12 CreateNewObject(psc) const (default ReturnZero_4; As
  0x981AA0 allocates a 0x30 GASObject), 13 GetNumArgs pure (CFunction ReturnMinusOne, As returns the argument count at +0x58).
  gfx's GASFunctionObject instead holds `GASFunctionDef* Def` at +0x30 and has Invoke(fn, frame) const, four operator==/!= virtuals and ToFunction on the
  object: it is the same design one release later, so its unchecked users (GFxAction_unit.cpp 17 mentions, GFxValue_unit.cpp, 30 one-function units)
  go through Def and cannot coexist with the game's class.
- GASCFunctionObject: GASFunctionObject + native function pointer at +0x30 (size 0x34); ctor 0x981860/0x981890/0x981920, Invoke 0x981090 (a
  call whose target is an object with interface slot 17 true gets a fresh GASFnCall with the object's +0x38 as `this`).
- GASAsFunctionObject (size 0x6C, ctor 0x981970, dtor 0x981AE0): +0x30 string data (reference count at +0, freed with GMemory::Free: the older
  string buffer layout, not gfx's DataDesc with RefCount at +8), +0x34 object pointer, +0x38 counted pair, +0x3C action-buffer pointer (released
  through its vtable), +0x40 with-stack array (12 bytes), +0x4C start, +0x50 length, +0x54 argument array (12 bytes: ptr/size/cap, size at +0x58),
  +0x60 word, +0x64 string node (count at +0xC), +0x68 Function2Flags, +0x6A ExecType, +0x6B register count.
- Also different from gfx: GFxString's buffer (RefCount first in the game, third in gfx). Anything converted onto gfx's GFxString/GFxASString needs
  that settled too.
Conclusion: HG3 as briefed is a layer-by-layer rewrite (function objects, strings, GASFnCall, environment members) of gfx/ plus deletion of the
unchecked text that goes through the old shapes; stopped here after the interface step.

HG3 progress (measured on the 132 units that include gfx/ headers plus every unit converted: 698/701 MATCH, same 3 as before, nothing lost)
- Correction to the earlier string-buffer note: GASAsFunctionObject +0x30/+0x34 is a GWeakPtr<GFxMovieRoot> (proxy, object), +0x38 a
  GPtr<GFxCharacterHandle>, and the +0x54 member is a garray_cc<ArgSpec> whose default value (the register word and the empty-string builtin at +0x60/+0x64) occupies the
  tail. No string buffer difference is involved.
- gfx/ now has the game's GASFunctionObject (abstract, 0x30), GASCFunctionObject (+0x30 function), GASAsFunctionObject (0x6C), the 23-slot
  GASObjectInterface, the 139 string builtins, the object type numbering (Video at 5, VideoASObject 14, StyleSheet 31, NetConnection 32,
  NetStream 33, Date 34, AsBroadcaster 35) and the exe's GASFnCall (already 0x24, same layout). `Def`, GASAsFunctionDef/GASCFunctionDef users and the
  unchecked interpreter loop (GASActionBuffer::Execute, ProcessDeclDict) were removed from GFxAction_unit.cpp.
- Matched on the real classes (units rewritten, no private copies): 0x009817E0, 0x00981860, 0x00981890, 0x00981920 (function-object constructors),
  0x009206B0, 0x00980B60, 0x00980B70, 0x00981090 (CFunction IsNull/GetEnvironment/operator==/Invoke), 0x00981020 (GASSuperObject::ResetAltProto),
  0x00939C30 (GASSuperObject ctor), 0x00981970, 0x009811A0, 0x00981AA0 (As ctor, GetEnvironment, CreateNewObject), 0x00981490 (AddFrameBarrier),
  0x009814D0 (CallPush), 0x0099AE00 (GASObject::GetValue), 0x00980DE0 (ToFunction), 0x00920690 (DoesImplement).
- Method that works: write the member out of line in a unit with `// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS` (the
  Scaleform build has no /EHsc: that removes the unwind tables, so no throw() hacks are needed there), and move an in-class inline body to the unit when the exe
  has it out of line.
- Not matched yet: 0x00981120 (GASAsFunctionObject::GetTargetCharacter): the exe inlines GWeakPtr's conversion; cl 14.00 refuses __forceinline on
  that conversion operator (C4714), so the real form needs another spelling. 0x00981AE0 (As dtor): the exe's body has no vptr stores and the inline garray_cc
  destructor; ours keeps the stores. 0x00981B70 (As Invoke): dev/2026-11-24-HG3-981B70-draft.cpp.txt is the whole function on the real classes, compiles
  to 2386 bytes against the original's 2541 with the same call structure; what is left is register/stack allocation (the old private unit steered it with a
  struct of temporaries). The old private-copy unit stays on master until that matches.
- Not started: sprite Level (+0x1A8), SuppressActionErrors (+0xE8), the Set__proto__/Get__constructor__ signatures (env instead of string context), the unit
  conversions beyond these, the root-header switches.

## HG4 (2026-11-24): interpreter-unit conversion, measured scope; no code changed

Baseline: the 290 units that include one of the five root headers (GASObjectInterface/GASEnvironment/GASGlobalContext/GASFnCall/GASLocalFrame)
all MATCH (290/290, scratch/measure.py, 6 jobs); the 162 units reaching gfx/ headers: 158 pass, the four others are the known three plus
0x00981890 only while Set__proto__ was out of line (below).
Why no unit was converted: the units are not copies of one shape. The private classes by count (class definitions inside the 290 units):
GASObject 210, State 70, GASStringContext 57, GASString 50, Value/GASValue 94, RefObj/RefObject 107, FUN_00982C80 view 47, Pair 44,
Context 42, Table 39, Obj 38; each unit hand-fits them to one function's offsets. A conversion recipe per group does not exist because the
real classes differ from the exe's, not only from the copies. Measured on two samples:
- 0x009A8470 GASRectangleProto constructor on gfx (GASPrototype ctor + InitFunctionMembers + SetMemberRaw of GASValue(0)): 847 bytes against 1212 and
  a different frame; the exe's prototype constructor is inlined, interns its names itself (StringTable lookup + refcount) and builds each
  GASCFunctionObject with GMemory::Alloc + InitNewRefCountMem; gfx's loop shape is a different release. The 47 `FUN_00982C80` prototype
  constructors (GASPrototype<...> with State unk3c/unk48/unk54) need gfx's GASPrototype rewritten on the exe's members first.
- 0x0099CCA0 GASObject(GASEnvironment*) on gfx: layout differs (exe: GASFunctionRef state at +0x1C, +0x28/+0x2C plain members; gfx GASObject has
  Members hash, ResolveHandler, pWatchpoints, flags) and the exe's `GASObject::Init` 0x0099ADF0 is out of line. GASObject's real members must
  be settled from the constructors (0x0099CC40, 0x0099CCA0, 0x00981810 dtor) before any prototype/object unit can move.
Settled from the exe (item 3):
- Set__proto__ (0x00920440) and Get__constructor__ (0x009203E0) take the string context, as gfx declares them: 0x0099CCA0 passes `env + 0x78`
  (the string context embedded in the environment, `*psc` = global context) and the bodies read the builtin strings through `*(char**)arg + 0x120`
  (__proto__) and `+ 0x128` (__constructor__); Get__constructor__ returns a 12-byte GASFunctionRef through the hidden result pointer. So the
  earlier "environment instead of string context" note was a misreading; no signature change is needed.
- 0x00920440 on gfx's own body (`if (!pProto) SetMemberRaw(psc, psc->GetBuiltin(GASBuiltin___proto__), GASValue(GASValue::UNSET),
  DontDelete|DontEnum); pProto = proto;`) MATCHes (117 bytes) as an out-of-line function. But it must stay `__forceinline virtual` in
  gfx/GFxObject.h: the CFunction constructor 0x00981890 inlines it (virtual call through slot 12), while the proto constructors call 0x00920440 out of
  line. Taking it out of the header broke 0x00981890 (reverted). It becomes a unit when a unit that emits GASObject's vftable exists (the real
  GASObject constructors above), annotated `// FUNCTION: 0x00920440 GASObject::Set__proto__` like DataInterface::AddRef.
Not done (no evidence gathered): the three near misses (0x00981B70, 0x00981120, 0x00981AE0), sprite Level +0x1A8 and SuppressActionErrors +0xE8,
and the root-header switches (every one of the 290 units still defines its own copies; nothing could be switched).

HG4 follow-up (steps 1-4 of the coordinator's list, evidence only; nothing in include/ or src/ changed)
- GASObject members already agree with the exe: +0x18 Members (4-byte hash), +0x1C ResolveHandler (12-byte GASFunctionRef, Init 0x00980BA0),
  +0x28 pWatchpoints, +0x2C ArePropertiesSet, +0x2D IsListenerSet; `GASObject::Init` 0x0099ADF0 is `IsListenerSet = false` only (5 bytes, out of line),
  the constructor initialises the other two inline. Nothing to rewrite in gfx/GFxObject.h's GASObject (the two outputs of 0x0099CCA0 on the real
  class differ only by what is below).
- 0x0099CCA0 on the real class (scratch test) differs by three things: (1) the exe calls `GASGlobalContext::GetPrototype(GPtr<GASObject>*, type)`
  out of line (0x00939640, args: out pointer, type; ecx = global context = `*(env+0x78)`); gfx has it inline over `Prototypes.get`. (2) the exe's
  GASObject constructor stores only the final two vptrs (no GRefCountBase<GASObject> intermediate store); the real-class compile stores the
  base's vftable between the two base-constructor calls. (3) `Set__proto__` is out of line (0x00920440) while 0x00981890 inlines it (see above).
- 0x00939640 is not gfx's `Prototypes.get`: when the entry is absent it creates it (0x00939590: takes the builtin name string at
  `self + type*4 + 0x10`, finds a registry entry {creator function, GASFunctionRef} via 0x00939010, calls the creator with a result slot, stores
  the result into the entry, looks it up again) and returns the retained pointer. The game's GASGlobalContext therefore has a lazy built-in
  class registry that gfx's release does not (the extra hash members at +0x274/+0x278 and the 0x14 unknown bytes at +0x27C in the HG2 note are
  that). The registry's layout and the creator signature are the next thing to read from the global-context constructor; every prototype
  constructor (47 units) and the GASObject(env) constructor depend on the out-of-line GetPrototype.
- 0x00981AE0 (As destructor) on the real class: body and order agree with the exe up to the tail (the same `jmp` to the base destructor,
  the same release sequence; sizes 151 vs 138); the only difference is the two vptr stores at entry that the exe lacks, with or without
  `throw()`. The exe's scalar deleting destructor 0x009828A0 calls 0x00981AE0 directly. Unsolved: the spelling that makes cl drop dead vptr
  stores in front of a tail call to an out-of-line base destructor.
