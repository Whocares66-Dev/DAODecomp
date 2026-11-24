# Cluster MS: the mesh headers on the real types (2026-11-24)

Target: GraphicsStructures/Mesh.h and MeshChunk.h (and the related mesh headers) with no private SynchSafePointerList or
ECDynArray, on Multithreading/SynchSafePointer(List).h and ECBase/ECDynArray.h, every includer moved over;
BuildPrimitiveBlueprint 0x00557590 off `DAO_SSPL_LEGACY` and without its four macro renames.

## Done

| | Before (master 4f9434068) | After |
|---|---|---|
| private SynchSafePointerList(Base), ECDynArray, std::vector in Mesh.h | yes (a copy of each) | none |
| `DevBuffer`/`DevBase` stand-in in Mesh.h | yes | gone (`Graphics::RenderStream`) |
| MeshChunk.h `std::wstring name` | std::wstring | `ECBase::ECString` |
| MeshBuilderGFF.h `ResourceHandle` member | private handle view | `Multithreading::SynchSafePointer<Mesh>` |
| units on `DAO_SSPL_LEGACY` | 6 | 5 (BuildPrimitiveBlueprint left) |
| BuildPrimitiveBlueprint macro renames (`#define std/vector/ECDynArray/Mutex/SynchSafePointer...`) | 4 stacked groups | none |

- **Mesh.h** (real list, SynchSafePointer, ECString, ECDynArray; layout checked against the old header, which the three
  member functions matched): IMemoryFootprint at +0, `SynchSafePointerList<Mesh>` at +4 (vftable 0x00AF8C9C, virtual base
  at +0x74, 0xAC bytes in all), `ECString name` +8, `unk24` +0x24, `ownsDeviceBuffers` +0x28, `RenderStream*
  deviceBuffer0/1` +0x2C/+0x30, `ECDynArray<MeshChunk*> chunks` +0x38, `unk48[4]`, `ECDynArray<unsigned> field58` +0x58.
  `SetDeviceBuffer0` 0x005552B0 is declared (the exe calls it out of line; the library's folded name is
  `Stub::SetDword_0x2c`).
- **Device buffers are `Graphics::RenderStream*`.** The old `DevBuffer` (a class with a virtual at +0 and IMemoryFootprint
  at +4) is `RenderStream` (General::Token at +0, IMemoryFootprint at +4). `~Mesh` and GetMemoryFootprint match on it.
- **MeshChunk.h**: `ECString name` (the constructor 0x0057E410 calls 0x004C0D90, the pool string's); MeshChunk.cpp lost
  its `template<> std::basic_string` declarations. The rest of the header (the index-width data views for the
  destructor, the raw `bounds` storage) is untouched and still matches.
- **MeshBuilderGFF.h**: `SynchSafePointer<Mesh> mesh` at +4 (Load stores `new Mesh` through operator= 0x004F4710) and
  `GetMesh()` 0x0057F3F0 (LoadMesh calls it with `this` = the builder; the same body as
  PHYToBlueprintBuilder::GetBlueprint, which copies its own +4). MeshBuilderGFF.cpp lost its private SynchSafePointer
  template and TemporarySynchSafePointer.
- **Files moved, all on the real headers:** Mesh.cpp (3 MATCH), MeshChunk.cpp (7 MATCH), MeshBuilderGFF.cpp (3 MATCH),
  BuildSharedMesh 0x00537150 (**name-only on master, MATCH now**: ECString for the mesh name through a forceinline
  `AssignMeshName(Mesh*, const ECString&)` so the literal's temporary is built before the mesh is read, as the exe does),
  LoadMesh 0x00579A70 (off PHYToBlueprintBuilder.h's non-template SynchSafePointer and ResourceHandle; the Mesh handle is
  `SynchSafePointer<Mesh>`), BuildPrimitiveBlueprint 0x00557590.
- **Kept as before (same results as master):** GetBounds, RebuildRenderMesh, ApplyMorphVertices, MeshXMLBuilder::Finish,
  ReadClothMeshGroup compile and match unchanged on the new headers (they only use MeshChunk's fields; their own fake
  `namespace std` vectors are for their own purposes and are not Mesh's).

## BuildPrimitiveBlueprint 0x00557590: on the real headers, one exception

On the real headers (ObjectBlueprint.h, Mesh.h, MeshChunk.h, SynchSafePointer.h, ECDynArray.h) the function is
**byte-identical except the declaration-count flip** (`docs/compiler_tips.md`, "Declaration-count sensitivity"): score 8,
4 bytes, first difference at +0xFF, where the exe has `mov edx,[esp+0x68]` before `mov edi,[esp+0x18]` and ours the
reverse; every other instruction, the EH tables and the jump table line up (the checker's "size 1472 vs 1447" is the
jump table it counts, as on master, where the same function is also score 8 with the same four bytes). Same result as
master, so nothing is worse.

Evidence that this is the compiler's tie-break and not source: with one more declaration in the unit, the same body
MATCHes (an out-of-line `std::vector<unsigned>::insert` declaration, which an earlier draft had left in); removing it
puts the file back in the other window. That declaration names a member the unit never calls, so it is padding in effect
and is not in the file. The window settles with the real units around it (ObjectNodeMeshBlueprint's header and the other
functions of the original source file), not by declarations here.

What the match took (no hacks): the chunk is appended with plain `mesh->chunks.push_back(chunk)`, written inline in the
function (the old helper took the chunk as a parameter and passed `chunkAddress` and the value to a macro-renamed
`AppendChunk`). The exe calls `std::vector<unsigned>::insert` 0x004AC010 (the library's folded name for every pointer
vector's insert) on the slow path and stores the live register on the fast path; with the vector's own `push_back` and the
insert instantiated in the unit (body visible, so the compiler knows it does not touch the chunk's slot) both come out as
the exe's. Declaring the insert out of line loses it (score 888: every chunk field reloaded from the stack).

Still private in the file, as on master, each a cluster of its own: `ObjectNodeMeshBlueprint` (a 0x1D0 view; 18 files
carry views of it: it needs a real header with `ObjectNodeBlueprint`'s std::wstring names fixed first) and the
`Graphics::GraphicsDriver` slot view (GraphicsDriver.h is off limits; a header with 97 slots). `rootNodeBlueprint` is set
through a `reinterpret_cast<ObjectNodeBlueprint*>` until the node blueprint class has its header.

## Measured

Whole reach of Mesh.h, MeshChunk.h, MeshBuilderGFF.h (a textual include walk, `scratch/ms/reach.py`: 11 units) plus every
changed file, 21 functions in 11 files, against an export of master 4f9434068 (`git archive` into scratch/, checked with
the export's own tools): **MATCH 18 -> 19 of 21**, nothing worse, every file compiling, no new stand-ins (private copies
removed: SynchSafePointerList, SynchSafePointerListBase, ECDynArray, std::vector/wstring views, DevBuffer, two
SynchSafePointer views, ResourceHandle in MeshBuilderGFF).

| Unit | master | now |
|---|---|---|
| 0x00537150 BuildSharedMesh | DIFFERS (0 bytes, 2 name problems) | MATCH |
| 0x00557590 BuildPrimitiveBlueprint | DIFFERS 8 (the flip) | DIFFERS 8 (the flip, see above) |
| 0x00579A70 LoadMesh | DIFFERS 12 (0 bytes, 3 name problems) | DIFFERS 12 (0 bytes; the same 3 name problems) |
| the other 18 functions in 9 files | MATCH | MATCH |

## Names for the address library (exe evidence)

1. 0x0057F3F0 `GraphicsStructures::PHYToBlueprintBuilder::GetBlueprint` is also `MeshBuilderGFF::GetMesh` (it returns a copy
   of the Mesh handle at +4): LoadMesh 0x00579A70 calls it with `this` = the stack `MeshBuilderGFF` and passes the result to
   `AddMesh`. One body for two classes; the PHY name is the other caller's.
2. `MeshBuilderXML2::GetBlueprint` (the slot LoadMesh calls on the XML builder) also returns the Mesh handle: its result goes
   to `AddMesh` exactly as the GFF builder's does.
3. 0x005552B0 `Stub::SetDword_0x2c` is `Mesh::SetDeviceBuffer0` (BuildSharedMesh stores the vertex stream through it).
4. 0x004C3970 `ECBase::ECString::ToLowerAscii() const` is not declared in ECString.h (off limits here): LoadMesh keeps a
   `String` view for it; 0x00C31DC4 `s_mshExtension` is named as a function-local static of LoadMesh by the library
   (`...LoadMesh::s_mshExtension`) and is declared as a global: that name fails the checker's comparison (no code
   difference).
5. 0x0040D610 is `ECBase::ECDynArray<unsigned int>::ECDynArray(unsigned int)`: Mesh's chunks (+0x38) and field58 (+0x58) are both
   built with it (0x0055578E, 0x0055579C), so both are 4-byte-element arrays; chunks holds `MeshChunk*`.

## structs.csv evidence (for addr-lib)

| Struct | Offset | Type | Field | Evidence |
|---|---|---|---|---|
| GraphicsStructures::Mesh | sizeof 0xAC | | | 0x0055771B push 0xAC; 0x00557720 call operator new; 0x00557743 call Mesh::Mesh (BuildPrimitiveBlueprint); GetMemoryFootprint 0x005553D5 adds 0xAC |
| GraphicsStructures::Mesh | 0x04 | SynchSafePointerList<Mesh> | list base | 0x0055572B mov [esi+4],0x00AF8CBC; 0x00555749 call 0x00555670 (ctor on esi+4) |
| GraphicsStructures::Mesh | 0x08 | ECBase::ECString | name | 0x00555761 lea ecx,[esi+8]; 0x0055576C call 0x004C0D90 |
| GraphicsStructures::Mesh | 0x24 | int | unk24 | 0x0055577E mov [esi+0x24],1 (constructor); 0x0055781E mov [eax+0x24],1 (BuildPrimitiveBlueprint stores it again) |
| GraphicsStructures::Mesh | 0x38 | ECBase::ECDynArray<MeshChunk*> | chunks | 0x0055578E call 0x0040D610 on esi+0x38 with 0 pushed; BuildPrimitiveBlueprint appends the new chunk (inline push_back; the slow path calls 0x004AC010 at 0x005579A5) |
| GraphicsStructures::Mesh | 0x48 | unsigned int | vertexByteSize | 0x00557841 mov [eax+0x48],esi with esi = count*16 (BuildPrimitiveBlueprint); role INFERRED |
| GraphicsStructures::Mesh | 0x58 | ECBase::ECDynArray<unsigned int> | field58 | 0x0055579C call 0x0040D610 on esi+0x58 with 0 pushed |
| GraphicsStructures::Mesh | 0x2C / 0x30 | Graphics::RenderStream* | deviceBuffer0 / deviceBuffer1 | the device's CreateVertexStream / CreateIndexStream results (slots 21/22 of the submit driver) (the index stream stored at 0x005577DB mov [eax+0x30],edi); ~Mesh releases through slot 23; GetMemoryFootprint calls the IMemoryFootprint slot at +4 of the stream (RenderStream: Token at +0, IMemoryFootprint at +4) |
| GraphicsStructures::MeshChunk | 0x04 | ECBase::ECString | name | 0x0057E43B lea ecx,[esi+4]; 0x0057E448 call 0x004C0D90 (the pool string's constructor) |
| GraphicsStructures::MeshBuilderGFF | 0x04 | Multithreading::SynchSafePointer<Mesh> | mesh | 0x0057F280 constructor builds it with 0; Load 0x0057F2A0 assigns `new Mesh` through 0x004F4710 |
| GraphicsStructures::MeshBuilderGFF | 0x0C | void* | owner | 0x0057F280 mov [esi+0xC],owner; Load passes it to Mesh::Mesh as the device |
