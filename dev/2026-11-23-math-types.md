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
| Default constructor | user-declared, out of line, makes (0, 0, 0, 1) | 0x00462180: `fldz; fst [x]; fst [y]; fstp [z]; fld1; fstp [w]`. No direct call sites; reached through the vector constructor iterator (`push 0x00462180`) for arrays: GraphicsStructures::Array<Math::Vector4f>::operator= 0x00572936, SetCapacity 0x005729DD, CCPlaceable::GetModelTopHeight 0x0074CD06 (matched on master with an out-of-line `Vector4f()` and `Vector4f arr[8]`). |
| (x, y, z) constructor | inline, sets x, y, z only | Math::AABB::AABB 0x00451C10 stores 0 into x, y, z of its three Vector4f members (+0x110, +0x120, +0x130) and leaves w alone. |
| (bool unitW) constructor | out of line | 0x004CC060: copies Vector4f::UnitW() or Zero() (10 call sites). |
| In a union | not possible | Its user default constructor and operator= make it non-trivial. Copies of ours that put a Vector4f in a union are stand-in artifacts. |

Consequence for phase B: about 30 matched files on master default-construct a `Vector4f` local through a copy whose
constructor is empty (e.g. AnimBase::SetPosition 0x00A5CDF0: `Math::Vector4f p;` then field stores, no call). With
the real out-of-line constructor that becomes `call 0x00462180`: measured, SetPosition goes from MATCH to score 209
with a (0,0,0,1) constructor. So those originals did not default-construct a Vector4f there; each needs its real form
(an `__m128` local, the (x,y,z[,w]) constructor, or another type). That is file work, not a header choice.

Open, for addr-lib-agent:
- Two functions each are named `Math::Vector4f::Zero` (0x004CBFE0, 0x004D4E50) and `Math::Vector4f::UnitW`
  (0x00461FD0, 0x004CC020). One of each pair likely belongs to another type. The header declares 0x004CBFE0 and
  0x004CC020 (the pair Vector4f(bool) calls).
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
