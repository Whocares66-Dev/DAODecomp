# Cluster MT: the Graphics/Material* headers (2026-11-24)

Branch `worktree-agent-adc6b3223b431789c`, off master d3b172d80. Measured with `scratch/mt/measure.py` (every unit
reaching a Graphics/Material* header or a changed header, plus changed files; master exported with `git archive` and
checked the same way; compared by address across files): **559 -> 572 MATCH of 628, 14 better, 1 worse (StartElement
no longer compiles, see "Not done")**. No stand-ins added.

## Done

### The art parameters: one source file restored, one header per class
The exe interleaves MaterialArtParameter, Texture, Float, Vector4f and Matrix4x4f functions by kind over
0x0050F070..0x0050F670, and the subclass constructors keep `this` in edx across the call to the base constructor
0x0050F250 (its body visible): one original source file. Restored as `src/Rendering/MaterialArtParameter.cpp`
(31 functions, all MATCH except SetDefault 0x0050F540, name only, see below); the four split files and their three
private `MaterialArtParameter` constructor copies are gone. 0x00920030 (`lea eax,[ecx+0x14]`, far away in Scaleform's
range, the library's MaterialArtVector4f::GetValuePointer) is its own file.

| Class | Evidence | Header |
|---|---|---|
| MaterialArtParameter | vftable 0x00AF4FD8 (9 slots: GetType pure, five no-op setters, Validate 0x0050F2A0); ctor 0x0050F250: flag4/nameId/valid, 0x10 bytes | MaterialArtParameter.h (+ HasDefault, folded at 0x004ECF60) |
| MaterialArtTexture | vftable 0x00AF5060; 0x34 bytes; samplerName at +0x14 is a pool char string (assign 0x004C1670 of ECString::ToNarrow) | MaterialArtTexture.h (its MaterialArtParameter copy gone) |
| MaterialArtVector4f | vftable 0x00AF508C; values = ECDynArray<Math::Float4> (ctor 0x0046C3B0, Clear 0x00507F00, push_back 0x00507D70) | MaterialArtVector4f.h (its MaterialArtParameter copy and fake vector gone) |
| MaterialArtFloat | vftable 0x00AF5000, slot 9 min (folded 0x00977C30), 10 GetMax, 11 value address | MaterialArtFloat.h |
| MaterialArtMatrix4x4f | vftable 0x00AF5034, slot 9 matrix address | MaterialArtMatrix4x4f.h |
| MaterialArtEffectTexture | vftable 0x00AF44F4; names are ECStrings (operator= 0x004C2AB0) | MaterialArtEffectTexture.h (4/4 MATCH, was 3) |

New `Graphics/MaterialParameterNames.h`: the three members the art parameters call (Get 0x00506CD0, GetOrAddId
0x00506D40, GetName 0x00506870); its fields are not declared yet (its own units 0x005067A0.. carry layouts).

The art TU defines `inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}` like 48 other units: the interface's
destructor is empty and inline in the original (every derived destructor ends with the vftable store, no call).
IMemoryFootprint.h declares it out of line; fixing the header reaches ~225 units (a separate, measured step).

### Users moved onto the real art headers
- MaterialObject::ApplyParamDefaults 0x005028C0: MATCH (was name only): the parameter list is
  ECDynArray<MaterialArtParameter*>, the vector values ECDynArray<Math::Float4>, the per-class value pointers called
  through their own slots; its renames and private vector/ECDynArray gone (its private MaterialObject stays: 39 units
  carry one, a cluster of its own).
- EditorCommands::PasteFromClipboard 0x00998AF0 includes the real header (no namespace-wrapped copy).

### Two builder classes on the real ECString
- MaterialParamTemp (0xD8 bytes, ctor 0x0050AA90 kind 0x20): 12/12 MATCH (was 7).
- MaterialEffectParamTemp (0xC0 bytes, ctor 0x00509DD0 kind 0x800): 8/8 MATCH (was 3).
  Their name (+0x24) and default/effect-name (+0x40) setters are folded with MaterialPassTemp's SetVertexShader
  0x00509610 / SetPixelShader 0x005093A0; the units now call their own setters (the checker accepts the fold) instead
  of casting `this` to MaterialPassTemp.
- MaterialBuilderXML2::EndElement 0x0050C7E0 (MATCH) and MaterialParamSetTemp.cpp (6/6) include them plainly;
  EndElement's private std::vector/wstring/ECDynArray are gone (real ECDynArray; the parameter lists are iterated
  through const views, which is what the exe's const_iterator calls show).
- MaterialTechniqueTemp.h: its `std::wstring` forward declaration is skipped once the real <xstring> is in.

## Not done (blocks the merge)
- **MaterialBuilderXML2::StartElement 0x0050D090 no longer compiles.** It includes every builder header plainly;
  the converted two bring the real <string>, the others still declare legacy std::wstring/vector/ECString/
  ECDynArray/SynchSafePointer in the real namespaces. Fix: convert the remaining builder headers (MaterialTemp,
  MaterialSemanticTemp, MaterialLogicTemp, MaterialLogicTestTemp, MaterialTechniqueTemp, MaterialPassTemp (its fake
  _Tree/Map), MaterialInternalParamTemp, MaterialParamSetTemp, MaterialRequiredStreamTemp, MaterialEffectStageTemp,
  MaterialParamSetRef, and Material.h) the way MaterialParamTemp went. Better still, restore the builder's source file:
  0x00508D50..0x0050D8xx is one unit (every Temp class's ReadAttributes, setters, constructors and Build interleaved
  with MaterialBuilderXML2's own functions), i.e. MaterialBuilderXML2.cpp; that removes both hubs' rename blocks.
- Material / MaterialSemantic / MaterialTechnique / MaterialLogicBlock (Material.cpp's 9 name-only failures are its
  private vector), MaterialStateOverride, MaterialPassStateArray, the shader headers: not started.

## Names (for addr-lib-agent, via the coordinator)
- 0x004D4DD0 (Math::VectorUA4f::VectorUA4f(x,y,z,w)) is also Math::Float4::Float4(float,float,float,float):
  MaterialArtVector4f::SetDefault 0x0050F540 is byte-identical with a Float4 local (no destructor runs, so it is not a
  VectorUA4f) and fails only on that name. Float4.h already records the fold.
- 0x00920030 (`lea eax,[ecx+0x14]; ret`), named MaterialArtVector4f::GetValuePointer, sits in Scaleform's range and
  EditorCommands::PasteFromClipboard 0x00998AF0 calls it on a Scaleform object: a Scaleform getter folded with the
  vector parameter's slot 9; its own name is unknown.
- 0x004ECF60 (G2DA::IsLoaded) is also MaterialArtParameter's default flag getter (`mov al,[ecx+4]`), called by
  ApplyParamDefaults (it matches with the fold already).

## MT2 (continuation)

Branch `worktree-agent-aa92d600de0775770`: MT's branch (c59ec4373) merged onto master ff589991b, then:

- **Graphics::Material on the real types** (Material.h from the exe: IMemoryFootprint at +0, SynchSafePointerList<Material>
  vbtable +4, semantics ECDynArray +8, default semantic +0x18, name ECString +0x1C, valid +0x38, serial +0x3C, the virtual
  list base at +0x40, 0x78 bytes; vftable 0x00AF4210 read slot by slot). Material.cpp 12/12 (master 3 + 9 name-only); its
  std/wstring/__COUNTER__ macros are gone. SetVertexPositions/EvaluateAgeMap now include ECDynArray.h (both MATCH).
  RebindPasses matches only with VC8's own vector::size: the compiler itself calls 0x0067D390 out of line in the loop
  once its inline budget is spent (an explicit out-of-line specialization makes every size() a call, and loses).
- **Every builder header on the real types** (one class each, vftables read from the exe, the folded getter slots named):
  MaterialTemp, MaterialSemanticTemp, MaterialLogicTemp, MaterialLogicTestTemp, MaterialTechniqueTemp, MaterialPassTemp
  (its fake _Tree/Map is the engine Map<unsigned,void*> at +0xD4), MaterialInternalParamTemp, MaterialParamSetTemp,
  MaterialRequiredStreamTemp, MaterialEffectStageTemp, MaterialParamSetRef, MaterialUnknownTemp. New
  Graphics/MaterialBuilderXML2.h and Graphics/MaterialEffectPass.h (MaterialEffectPass : MaterialPass, vftable
  0x00AF4370, 0x128 bytes). MaterialTechnique.h's MaterialPass gains the builder's calls and its 0x114-byte size; its
  TechniquePassState destructor is out of line (no global Stub class). MaterialSemantic.h's MaterialLogicBlock declares
  Validate. SynchSafePointerListBase declares GetListByteSize (the folded 0x004D7C20).
- **StartElement 0x0050D090 and EndElement 0x0050C7E0 MATCH on the plain headers** (EndElement's 30 rename macros gone).
  StartElement needs ECDynArray::Add (new, inline: push_back through vector<unsigned int> with the value as a temporary,
  the exe's 0x0049D170), the out-of-line push_back declared __declspec(noalias), and MaterialUnknownTemp's and
  MaterialLogicTestTemp's constructors declared throw() (no cleanup state around their new).

Measured once over 882 units (every unit reaching a changed header, by file name with relative includes, plus every
changed file), against an export of master ff589991b checked the same way: **1798 -> 1855 MATCH, 33 better, 3 worse,
no unit stops compiling, no address lost.** No class definitions added in src (the private `String`, `Core`, `Stub` and
MaterialTextureParam declarations are the files' existing ones).

### Worse (blocks the merge)
- MaterialPassTemp::AddParam 0x0050BD20 and AddInternalParam 0x0050BE00 (MATCH on master, 196 now): the exe passes
  TryFind's key as the address of a copy and builds the insert pair in the find result's slots; master got that from its
  fake Map's pointer-out TryFind/insert. Not solved on the real Map (TryFind by value, std::map::insert).
- MaterialPassTemp::ReadAttributes 0x00509090 (name-only on master, 135): the temporaries' stack slots (+0x34 in the exe,
  +0x18 here); a named ECString local for the Effect value adds a /GS cookie the exe does not have.

### Not done
- The builder's source file (0x00508D50..0x0050D8F0) is not restored yet: the per-class files compile and match on the
  clean headers, so the merge into one MaterialBuilderXML2.cpp is now mechanical (tools/tu_merge.py), but the
  per-file private declarations (String, Core, the push_back specializations) must be unified first.
- MaterialSemantic.h, MaterialTechnique.h and MaterialPass still declare std::wstring strings (the exe's are ECStrings,
  same layout): the builder bridges them with reinterpret_cast. MaterialLogicBlock.h keeps its array view (MaterialLogicTemp
  includes it under a rename, as before).

### structs.csv evidence (constructor field writes)
| Class | Rows |
|---|---|
| Material (0x78) | +0x08 semantics ECDynArray: 0x005037FA lea ecx,[esi+8]; +0x18 default semantic: 0x00503812 mov [esi+0x18],0; +0x1C name ECString: 0x0050380A lea ecx,[esi+0x1C]; +0x38 valid: 0x0050381E mov byte [esi+0x38],1; +0x3C serial: 0x00503828 mov [esi+0x3C],edx; +0x40 list base: 0x005037BA lea ecx,[esi+0x40] |
| MaterialTemp (0x3C) | +0x08 semantics: 0x0050CFFA; +0x18 name: 0x0050D00D; +0x34 handle SynchSafePointer<Material>: 0x0050D01A lea edi,[esi+0x34] |
| MaterialSemanticTemp (0x48) | +0x08 name: 0x0050ACBF; +0x24 renderClass: 0x0050ACD5; +0x40 logic: 0x0050ACE9; +0x44 semantic: 0x0050ACE2 |
| MaterialLogicTemp (0x40) | +0x08 name: 0x0050C0A2; +0x24 children ECDynArray: 0x0050C0B5; +0x34 testFlags: 0x0050C0C2; +0x38 block: 0x0050C0C5; +0x3C technique: 0x0050C0C8 |
| MaterialTechniqueTemp (0x38) | +0x08 name: 0x0050C12F; +0x24 passes: 0x0050C147; +0x34 technique: 0x0050C154 |
| MaterialPassTemp (0xEC) | +0x08/+0x24/+0x40/+0x5C/+0x78 ECStrings (name, vertex shader, pixel shader, state, effect): 0x0050C423, 0x0050C435, 0x0050C442, 0x0050C44F, 0x0050C45C; +0x94 params, +0xA4 internal params, +0xB4 required streams, +0xC4 effect stages: 0x0050C46A, 0x0050C47B, 0x0050C48C, 0x0050C49D; +0xD4 Map<unsigned,void*>: 0x0050C4AD lea edi,[esi+0xD4]; +0xE8 pass: 0x0050C4DD |
| MaterialInternalParamTemp (0x68) | +0x08 type: 0x0050979F; +0x24 name: 0x005097B5; +0x40 stage: 0x005097CF mov word [esi+0x40],0xFFFF; +0x44 samplerName: 0x005097C2; +0x60 param: 0x005097D5; +0x64 usage: SetUsage 0x00509870 |
| MaterialParamSetTemp (0x44) | +0x08 name: 0x0050C2C2; +0x24 art params: 0x0050C2DA; +0x34 internal params: 0x0050C2E9 |
| MaterialRequiredStreamTemp / MaterialEffectStageTemp / MaterialParamSetRef (0x24) | +0x08 name: 0x0050A3F2 / 0x0050A312 / 0x0050A1C2 |

0x004ECF60 (the default-flag getter, `mov al,[ecx+4]`) is called non-virtually by MaterialObject::ApplyParamDefaults
0x005028C0 at 0x005029A6, 0x00502A02, 0x00502AB9 and 0x00502B6C.

## MT3 (continuation)

### The restored source file
`src/Rendering/MaterialBuilderXML2.cpp` is the builder's translation unit, 0x00508D50..0x0050D8F0, in address order
(tools/tu_extent.py shows the Temp classes' and MaterialBuilderXML2's functions interleaved over the whole range, so
it was one object). It replaces 18 per-class files and the builder's FindParamSet, destructor and TakeResult files,
which still carried a private vector, wstring and SynchSafePointer; those three are rewritten on the real header and
match. Map<unsigned int, void*>::ValueOrDefault 0x0050B4D0 sits in the range ("defined here"): its body is now
defined in this file (it matches) and its stand-in file src/Core/0x0050B4D0_Map_ValueOrDefault.cpp is gone.
88 functions, 86 MATCH.

Still outside the file (each in the range, so they belong in it once their headers are real):
- MaterialLogicTemp.cpp (6 functions): it reaches MaterialLogicBlock.h, which defines its own ECBase::ECDynArray and
  Stub, and MaterialSemantic.h carries a second copy of MaterialLogicBlock. Settling MaterialLogicBlock (its own unit
  MaterialLogicBlock.cpp has a fake array view too) comes first.
- The constructor 0x0050C670: it needs XMLBuilderBase's static callbacks, and XMLParser2/XMLBuilderBase.h defines
  its own IBuilder (void* signatures), which clashes with the real XMLParser2/IBuilder.h. ScaleformAtlasReader.h,
  SimpleXMLBuilder.h and MaterialObjectBuilderXML2.h carry more copies: an XMLBuilderBase cluster of its own.
- The in-range COMDATs ECDynArray<MaterialBuilderTemp*>::At 0x0050AD70, ECDynArray<?>::Back 0x0050B5A0 and
  ECDynArray<void*>::RemoveAtSwap 0x0050BA70 keep their own (stand-in) files for now.

### The three worse functions
- MaterialPassTemp::ReadAttributes 0x00509090 now MATCHES (name-only on master): `effect = static_cast<const
  ECString&>(text)` converts at the assignment (the exe recomputes the temporary's address for operator=); the
  explicit `ECString(text)` reuses the constructor's eax and takes another slot.
- AddParam 0x0050BD20 and AddInternalParam 0x0050BE00 still differ (191 / 196; MATCH on master through a private map
  whose find result the insert pair aliased). Findings: the exe passes TryFind's key as a temporary in the dead
  `fromSet` slot and hoists both branches' argument pushes above the branch (`TryFind((int)nameId)`, an int-to-unsigned
  conversion, reproduces the first 0x57 bytes, but there is no evidence nameId is signed, so it is not kept); the
  found value is kept in ebp with a copy passed to IndexOf; the exe's frame is 4 bytes larger, with the find result
  below the insert result. Making ValueOrDefault's body visible did not change them. Recorded exceptions.

### MT2's unusual declarations, reviewed
- `throw()` on MaterialUnknownTemp's and MaterialLogicTestTemp's constructors: removed. With their bodies in the
  same file (0x0050AC70, 0x0050A2A0) the compiler knows they cannot throw, and StartElement still matches.
- `__declspec(noalias)` on the out-of-line vector<unsigned int>::push_back: still needed. Without it StartElement
  scores 258 (the new expressions' cleanup-state stores move). Kept, with that as its only evidence; the original's
  form for this is not found.
- push_back through vector<unsigned int> (ECDynArray::Add): kept; the exe calls the one folded body the library names
  vector<unsigned int>::push_back, and the value as an unsigned temporary shares the new expression's slot.

### Other changes
- XMLParser2::IBuilder's destructor is inline (`virtual ~IBuilder() {}`): ~MaterialBuilderXML2 0x0050C740 stores
  IBuilder's vftable itself at 0x0050C79F with no call. 0x0057F970 is the link's out-of-line copy (IBuilder.cpp keeps
  the annotation with no body, as IMemoryFootprint.cpp does). The inline workarounds in MaterialStateBuilderXML2.cpp,
  SQProgramBuilderXML2.cpp and FontBuilderXML2.h are gone.
- MaterialTextureParam::Create 0x00510660 declared on the real MaterialTextureParamRef.h (the private copy is gone).
- `#undef FindResource` after the includes: MaterialTechnique.h includes <windows.h>, whose macro renames
  FrameBufferEffect::FindResource.

### For addr-lib-agent (the coordinator's two questions)
1. Material +0x40, Multithreading::SynchSafePointerListBase, is 0x38 bytes. Its constructor 0x004FA3D0 stores the
   vftable at +0 (0x004FA3FD), builds the holder array at +4 (ECDynArray(unsigned) 0x0040D610 on esi+4, 0x10 bytes),
   leaves +0x14 for the strong count, and builds the Mutex at +0x18 (0x004FA40C lea ecx,[esi+0x18]; call
   Mutex::Mutex 0x004CB280). The Mutex is 0x20 bytes: a 0x18-byte critical section, lockCount at +0x18
   (0x004CB297 mov dword ptr [esi+0x18],0) and the recursive byte at +0x1C (0x004CB294 mov byte ptr [esi+0x1c],al),
   padded to 4. So the list base ends at 0x18 + 0x20 = 0x38, and Material at 0x40 + 0x38 = 0x78 (its size). The
   undefined byte(s) at +0x35..+0x37 of the list base are the Mutex's padding after `recursive`.
2. 0x004ECF60: our MaterialArtParameter.h called it `HasDefault()` (bool, `mov al,[ecx+4]`); renamed to `IsDefault()`
   to follow addr-lib's `Graphics::MaterialArtParameter::IsDefault` (ApplyParamDefaults 0x005028C0 still matches).

### MT3 measurement
Whole reach (1,028 units: every src file reaching a changed header by name, plus every changed file), branch against
an export of master 6ddf3418f checked the same way: master 2,026 of 2,137 MATCH, branch 2,060 of 2,136; 37 better,
3 worse, every unit compiles except src/Resources/IBuilder.cpp, which is now an annotation with no body by design
(0x0057F970, the inline destructor's out-of-line COMDAT, as IMemoryFootprint.cpp). The 2 real losses are AddParam
0x0050BD20 (191) and AddInternalParam 0x0050BE00 (196), above.
