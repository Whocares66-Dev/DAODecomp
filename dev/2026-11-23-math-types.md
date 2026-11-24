# Math types from the exe (step 3, phase A)

Every decision below rests on the exe (DAOrigins.exe GOG 1.05) or on a compile that reproduces it byte for byte. Probes
are in `build/math/probe/` (ignored): `python build/math/probe/mk.py <header> <probe>` compiles `defs/<probe>.txt` and
compares it.

## Math::Vector4f (include/Math/Vector4f.h)

| Question | Answer | Evidence |
|---|---|---|
| Size, alignment | 16 bytes, 16-aligned, through an `__m128` member | `structs.csv`: 152 of 152 Vector4f members with instruction evidence sit on a 16-byte offset (the 2 that don't are INFERRED rows). The exe has 3,917 `movaps` and no `movups`; 1,032 functions align their frame (`and esp,-16`), among them Vector4f::Distance and Matrix4x4f::operator=. |
| Data | `union { __m128 v; struct { float x, y, z, w; }; }` | Distance 0x004519D0 and Dot4 0x004D4950 load both arguments with `movaps` and compute in SSE; written as `_mm_sub_ps(a.v, b.v)` / `_mm_mul_ps(a.v, b.v)` over this layout they MATCH (probes c, d). |
| Copy | implicit (block copy of the union: `movaps`) | Matrix4x4f::operator= 0x00451B30 copies its four rows with four `movaps` pairs: `row0.v = src.row0.v; ...` MATCHes (probe b). TranslationFromVector4 0x004D3B80 copies an identity matrix the same way. |
| operator= | user-declared, out of line: `if (this != &o) memcpy(this, &o, sizeof(*this)); return *this;` | 0x00461FA0 (6 call sites): self check, then four `mov` pairs. Member-wise `x = o.x` gives `fld/fstp` (probe a, 16 bytes differ); memcpy MATCHes (probe a2), as does a 16-byte struct copy (a3). |
| Default constructor | trivial, inline: `Vector4f() {}` | Members and locals are built with no call: AnimBase::SetPosition 0x00A5CDF0's local (MATCH needs no call; a (0,0,0,1) constructor makes it score 209), AABB::AABB's three members (only xyz stored), and 34 units across seven subsystems (helper H3's probe). 0x00462180 ((0,0,0,1)) is another 16-byte type's constructor: it is only ever reached through the vector constructor iterator (element size 0x10) in Array<?>::operator=/SetCapacity and CCPlaceable::GetModelTopHeight's 8-element array. |
| (x, y, z) constructor | inline, sets x, y, z only | Math::AABB::AABB 0x00451C10 stores 0 into x, y, z of its three Vector4f members (+0x110, +0x120, +0x130) and leaves w alone. |
| (bool unitW) constructor | none: it is VectorUA4f's | addr-lib-agent b51851e: 0x004CC060 stores with fld/fstp on unaligned objects (EclipseGame +0x54, ReadNodeRotation esp+4); its Zero 0x004CBFE0 and UnitW 0x004CC020 build unaligned statics through VectorUA4f's copy constructor. Vector4f's own UnitW is 0x00461FD0 (16-aligned static 0x00C1EEF0). |
| In a union | not possible | Its user default constructor and operator= make it non-trivial. Copies of ours that put a Vector4f in a union are stand-in artifacts. |

Correction (group 0, after helper H3's measurement): phase A first took 0x00462180 for Vector4f's default constructor.
It is not: Vector4f's is trivial, and the files that build arrays through 0x00462180 (GetModelTopHeight, Array<?>) hold
another 16-byte type with a (0,0,0,1) constructor.

Open, for addr-lib-agent:
- Settled by addr-lib-agent (b51851e): 0x004CC060 (the bool constructor), 0x004CBFE0 (Zero) and 0x004CC020 (UnitW) are
  VectorUA4f's; Vector4f::UnitW is 0x00461FD0. 0x004D4E50 (named Vector4f::Zero) builds an unaligned static through
  VectorUA4f(x,y,z,w) 0x004D4DD0, so it is not Vector4f's either; the header doesn't declare it.
- Most member signatures in ghidra_fixes.csv are `void*`, read from our stand-ins; the header gives them real types
  where the code shows them (Distance and Dot4 take `const Vector4f&`, proven by probes c and d).

## The other math types (evidence for phase B)

| Type | What the exe shows |
|---|---|
| Math::VectorUA4f | Unaligned 4 floats, no `__m128`. Out-of-line constructors: default (0,0,0,0) 0x0095BA40; copy from `const VectorUA4f*` (x87 copy) 0x004621A0; from `const void*` (int copy) 0x00933D70; (x, y, z, w) 0x004D4DD0. |
| Math::Matrix4x4f | Four 16-aligned rows (`movaps` copies). Default constructor out of line = identity (0x00A55F00). operator=(const Matrix4x4f&) out of line, per row `row.v = src.row.v` (0x00451B30, MATCHes). Its rows are Vector4f (probe b). |
| Math::AABB | Polymorphic (vftable 0x00AE70BC, the CollisionObject base's slot at +0). Vector4f members at +0x110, +0x120, +0x130. operator= 0x00452F40 calls the base's operator= (0x004522E0) then copies the three members with `movaps`. |
| Math::Sphere | Polymorphic (vftable 0x00AE70DC). Center Vector4f at +0x10 (x, y, z = 0), radius at +0x20 = 1 (0x004D4F40). |
| Math::Plane | Polymorphic (vftable 0x00AE70E4). Normal (0, 0, 1) at +0x10, distance at +0x1C = 0 (0x004D4250). |
| Quaternion, Vector3, Color4 | No such class in the address library. Three of our headers define three different Color4 (ObjectNodePointLight.h 4 floats with a zeroing constructor, FBRenderTargetResource.h 4 ints with operator=, ReadXMLAgeMapElement's 4-float constructor). Settle per use in phase B. |
