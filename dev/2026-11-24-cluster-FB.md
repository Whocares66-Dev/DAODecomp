# Cluster FB: the frame-buffer effect headers and General::SafePointer (2026-11-24)

## Two families named SafePointer

The 40 src files defining a class `SafePointer` were two different things:

| Family | What it is | Where |
|---|---|---|
| `General::SafePointer<T>` | the real class: {T* target +0, unsigned char weak +4}; T derives from `General::SafePointerList<T>` at offset 0 (every member passes the target itself as the list's `this`). One instantiation, on `Renderer::ObjectNodeLightReference` (list vftable 0x00AE7BE0, RTTI typeinfo 0x00BF2738) | the six `src/Core/0x0046xxxx_General_SafePointer_*` files, the four LightList files, `LightSlot.h` |
| "General::SafePointer::Assign" | not a General class: the address library's old name for 0x00458420, now `Multithreading::SynchSafePointer<?>::operator=(T*)` (ID 2380; its twin 103351 renamed too). Files declared a one-member `General::SafePointer { Assign(void*); }` to call it | about 25 files and 7 headers |

### General::SafePointer<T>, from the exe

| Member | Address | Body |
|---|---|---|
| `SafePointer(T*)` | 0x00462CC0 | target = p, weak = 0, `p->AddReference(this, 0)`; ret 4 |
| `SafePointer(const SafePointer&)` | 0x004629E0 | guards `this != &other`; weak, target, `AddReference(this, weak)` |
| `operator=(const SafePointer&)` | 0x00462A10 | RemoveReference on the old, then as the copy |
| `operator=(T*)` | 0x00462CE0 | RemoveReference on the old, weak = 0, AddReference(this, 0) |
| `Reset()` | 0x00462920 | RemoveReference(this, weak), target = 0 |
| `MakeWeak()` | 0x0046A5E0 | weak = 1, `ReleaseStrongReference()` on a strong target (tail jump) |
| `~SafePointer()` | inline | `Reset()` (LightSlot's destructor 0x0046AC30) |

`include/General/SafePointer.h` now declares that template; `include/General/SafePointerBodies.h` holds the bodies;
the six member files are explicit instantiations on ObjectNodeLightReference (all six MATCH). LightSlot.h's private
`General::SafePointer` + fake `SynchSafePointer : General::SafePointer` are gone: `LightSlot::light` is a
`General::SafePointer<ObjectNodeLightReference>` (LightSlot.cpp 4/4, the LightGroup files match). The four LightList
files include the real header (their private LightList/vector views remain: the LightList cluster, 9 files).

structs.csv rows: General::SafePointer<Renderer::ObjectNodeLightReference> sizeof 8; +0 ObjectNodeLightReference* target
(0x00462CC5 `mov [esi],ecx`); +4 unsigned char weak (0x00462CC9 `mov byte ptr [esi+4],0`; 0x0046A5E0 `cmp byte ptr [ecx+4],0`).

### The misnamed "Assign" callers, onto the real SynchSafePointer

Each file's private `General::SafePointer` (and private `SynchSafePointer` where it had one) is gone; the field or local
is the real `Multithreading::SynchSafePointer<T>` and the call is its `operator=(T*)` (0x00458420):
MaterialObjectManager.cpp (Load), CreateTreeFromXml, GuiMovie's destructor, ~GUIPaperdoll, the GTextureD3D9Impl
constructor and ReleaseTexture, CommandCreateCreature.cpp, GameModeDialog::Leave, ShutdownPrimitives, LoadMorph,
MeshXMLBuilder::TakeModel, MeshBuilderXML2::TakeResult, ModelHierarchyReader::ReadGff4, MakeTextureHandle,
LoadWithD3DX, the TextureManager constructor. All match as on master.

Left (other clusters): 0x00458420's own file (its body belongs in Multithreading/SynchSafePointerBodies.h: SP chain);
the Material runtime files (fork SP3); AnimationTree.cpp (SP's AnimationTree target); CCArea::SetCurrent and
CommandCreateMorph.h/EclipseUmbraCommander.h (their `ResourceHandle : General::SafePointer`, the ResourceHandle
cluster: ResourceHandle.h has 71 includers and 15 private copies); ComposeMorphTask.h, CommandApplyMorph.h,
PHYToBlueprintBuilder.h (private SynchSafePointer copies: SP chain); ClearTextureList1F4 (`vector<General::SafePointer>`,
the library's name for 0x004F7F00).
