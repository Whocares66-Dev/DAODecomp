# Cluster EL: ECDynArray element reads; MaterialLogicBlock, MaterialSemantic, SynchSafePointerListBase (2026-11-24)

Off master 31cceb8fc. Measured once over 64 units (the whole reach of MaterialLogicBlock.h, MaterialSemantic.h,
SynchSafePointerListBase.h and SynchSafePointerList.h, plus every changed file) against an export of 31cceb8fc checked
the same way: MATCH 211 -> 213 of 232, nothing worse, every unit compiles, no stand-ins added.

## The element-read form: no ECDynArray.h change needed

XB found MaterialLogicBlock::VisitShaders 0x00507500 re-tests the start and re-reads the end inside each element read,
and thought ECDynArray.h's GetOrDefault dropped those tests. On the current header it does not: VisitShaders MATCHes
with `for (i < children.size()) (*children.GetOrDefault(i))->...` and equally with `children[i]` (operator[] ->
CheckedAt). Count() is the one form that does not (score 71). The re-tests are the loop's VC8 size() plus the element
read's own null/bounds test; nothing hoists them because a call sits between iterations. So ECDynArray.h is unchanged.

## MaterialLogicBlock (9/9 on the real header)

- include/Graphics/MaterialLogicBlock.h: the class on the real ECDynArray<MaterialLogicBlock*> (+4); its private
  ECDynArray, Stub and the MaterialTechnique.h push_macro wrapper are gone; forward-declares MaterialTechnique.
- GetMemoryFootprint 0x00507450: `int count = children.size();` (the count spills to the dead parameter slot by
  register pressure; no volatile needed).
- AddChild 0x005076C0 takes the block pointer (the library's signature: void* child) and pushes it directly; the push
  is the one folded push_back 0x0049D170.
- The header declares SetName and SetTestFlags, which MaterialLogicTemp::Build calls (folded with Stub::NoOp_4
  0x00455850 and Stub::SetDword_0x1C 0x0081CDD0), so MaterialLogicTemp's `#define AddChild(...)` injection is gone.
- MaterialSemantic.h forward-declares the block (it only holds the tree) instead of carrying its own copy;
  MaterialSemantic.cpp includes the real header. Including it from MaterialSemantic.h broke two units with their own
  fake std (SOMaterialSort, SubmitPass).
- MaterialLogicTemp.cpp's six functions (0x00508F10..0x0050C070) moved into src/Rendering/MaterialBuilderXML2.cpp in
  address order (95 blocks; same 7 failures as master: 5 `String::` name drifts, the 2 recorded exceptions).
  Note: tools/tu_merge.py's line-dedup of preambles mangles a restored file's preamble (it drops repeated `};`
  lines); the merge here kept the builder's preamble and only added the include.

## SynchSafePointerListBase: real mode on the real ECDynArray; 11 legacy units remain

- The real mode now declares the class on `ECBase::ECDynArray<unsigned int> holders` (+4; constructor 0x004FA3D0
  builds it with 0x0040D610), `strongCount` (+0x14) and the real `Mutex` (+0x18), per addr-lib's structs rows.
- AddHolder (0x004D7360, const copy 0x004F45B0) takes the holder's address: `AddHolder(const void* holder, bool)`
  pushing `(unsigned int)holder`. The exe converts the argument into a temporary in its own slot before the push; with
  an `unsigned int id` parameter no form short of a private by-value helper (master's PushHolder) reproduced it.
  Remove 0x00538C90's library signature already has `void* holder`.
- SynchSafePointerListBase.cpp (9/9; RemoveHolder and Remove now MATCH, name-only on master: GetRange) and
  SynchSafePointerList.cpp (22/22) are on the real header: holders.GetRange / RemoveAt / Back, the out-of-line
  vector::empty declared, the holder released through SynchSafePointer<T>::operator=(0) (0x00458420). Their #define
  renames, PushHolder and the Core/General::SafePointer stand-ins are gone. Each includes ECBase/ECDynArray.h first so
  the header takes its real mode.
- The eight AddHolder callers (SynchSafePointer members, General::SafePointer::Assign, ResourceHandle) pass `this`
  and include ECDynArray.h first; all match as on master.
- Not moved: the header keeps its legacy branch (now under #else) for 11 units that isolate it with renames and carry
  private SynchSafePointer/SafePointer/vector views: AnimationManager::GetTree, CCCreature AcquireItemMessage,
  MaterialState x2, MaterialObject x2, BuildPrimitiveBlueprint, ObjectBlueprint, Morph x2, PendingLoads::QueueLoad.
  Three of them (AcquireItemMessage, MaterialState 0x004FB7E0, Morph 0x0056EC40) also define their own std::pair /
  wstring after the include. Each needs a rewrite onto the real SynchSafePointer.h: the SynchSafePointer cluster.
