# The 16-byte vector family: what the exe has (tc6/vector_family, base a15b4fbcc0)

## 1. Inventory (libclang, 423 units that reach a vector header; casts deduplicated by source position)

1775 explicit casts with a vector-family type on either side. Largest groups (from -> to, what the result feeds):

| from -> to | n | fed to |
|---|---|---|
| Math::Vector4f* -> Vector3* | 271 | Vector3::Normalized 53, Quaternion::RotateVector 40, Vector3::NotEquals 22, ToAngle 20, CopyXYZ 18, Cross 15, Quaternion::GetYAxis 12, RotateAboutAxis 12, AngleBetween 7, Magnitude 7, Elevation 7, ProjectOnto 5, FromHomogeneous 5, ... |
| Math::Vector4f* -> float* | 136 | _mm_store_ps 34, _mm_load_ps 24, float* APIs (Matrix4x4f::MultiplyVector4, Grid, VM stack, Scale3, Lerp, ...) |
| float* -> __m128* | 126 | `*(__m128 *)p` loads/stores of float-pointer parameters |
| Vector3* -> __m128* | 99 | SSE loads/stores of objects typed Vector3 (they are 16-byte objects in the exe) |
| Math::Vector4f* -> __m128* | 82 | residue of vecview.py (the `.v` form changes those units' bytes) |
| Vector3f* -> Vector3* | 60 | Vector3 API on Vector3f objects |
| void* -> Math::Vector4f* | 56 | void* parameters |
| float* -> Math::Vector4f* | 42 | |
| void* -> __m128* | 40 | |
| float[] -> __m128* | 32 | |
| Math::Vector4f -> Vector3 (reference casts) | 26 | ToAngle 6, Magnitude 4, CopyXYZ 3, ... |
| ... local stand-in structs (AVector3, AlignedVec3, Quad, InputVector, AtmosphereVec4, ...) -> Vector3 / Vector4f / __m128 | ~120 | per-file overlay types (Job B of the cleanup rounds) |

Full list: inv_base.tsv (file, line, col, cast kind, from, to, API).

## 2. Which types are distinct classes (exe evidence)

| Type (library name) | Distinct? | Evidence |
|---|---|---|
| ::Vector3 | yes, 12 bytes, 4-aligned | Vector3::Zero 0x004D4F10's static is 0x00C2C028..0x00C2C033 with its guard at 0x00C2C034; callers pass unaligned 12-byte members: AnimBase::SetTintColor 0x00A5D730 `lea eax,[esi+0x1c]` -> NotEquals 0x004D4EF0, CScriptLocation::Equals `[edi+0x10]` -> Equals 0x004D4EB0, Morph::NodeInfo::WriteXML `[ebx+4]`, CCObject::OnOrientationChanged `[esi+0xa8]` -> ToAngle 0x004EE570, AnimBase::SetFacingFromDirection `[esi+4]` -> ToAngle; EC::ChunkManager::GetRoomBoundsMin/Max call CopyXYZ 0x004D4580 on a stack local in a frame that is not 16-aligned. |
| Vector3f | yes, 16 bytes, 16-aligned | its own default constructor 0x00451950 (zeroes x, y, z) reached through the vector constructor iterator with element size 0x10 (Array<Vector3f>::operator= 0x00A59E50, SetCapacity 0x0053F150, FixedArray 0x0074BF00, ...); its Zero 0x00465770 static is guarded and built with stores (a trivially constructed type would need neither). |
| Math::Vector4f | yes, 16 bytes, 16-aligned, trivial default constructor | members/locals built with no call (AABB::AABB 0x00451C10 stores only x, y, z); out-of-line operator= 0x00461FA0 (self check + 4 dword moves); its own aligned statics UnitW 0x00461FD0 (0x00C1EEF0) and UnitZW 0x0053DD30, no atexit. |
| Math::Point4f | yes (a Vector4f with a (0,0,0,1) constructor) | constructor 0x00462180 reached through the vector constructor iterator (16-byte elements): Array<Point4f>::operator= 0x005728C0, SetCapacity 0x00572980, CCPlaceable::GetModelTopHeight's 8 corners. A different default constructor from Vector4f's (trivial) and Vector3f's (zeroes x, y, z only). |
| Math::PointUA4f | yes, unaligned, has a destructor | GetOrigin 0x00456320's static 0x00C1EB34 is not 16-aligned and registers an atexit destructor (0x00AD53F0, an empty body); Array<PointUA4f> 0x00A5A140/0x00A59FB0 use the eh vector constructor iterator with destructor 0x005BDCF0 and a count cookie. Its constructor code is folded with Point4f's (ICF), but the destructor and the alignment differ. |
| Math::VectorUA4f | unaligned, out-of-line constructors | The lightmap offset and scale in Object::SetLightmapOnMeshNodes (0x00545A90) has no exit handler. Adding a destructor here introduces 52 extra bytes in VC8. Zero (0x004D4E50) builds its static at 0x00C2C014 through 0x004D4DD0. ObjectNode passes that address directly to the VectorUA4f array push at 0x0055F0F1. Morph and ApplyPose copy it into the same element type. TintBlock assigns it to two colours. |
| Quaternion | unaligned, empty destructor | Zero (0x004CBFE0) and UnitW (0x004CC020) build their statics at 0x00C2BEC8 and 0x00C2BEEC through the shared copy at 0x00933D70 and register empty exit handlers at 0x00AD57E0 and 0x00AD57F0. |
| Math::Float4 | unaligned, no destructor | The by-value element of resize at 0x0046C2F0 rules out a 16-aligned type (VC8 C2719). |
| __m128, float[4] | not classes | the payload of Vector4f (`v`) / Vector3f (`simd`); `*(__m128 *)&vec` views are the member. |

The bool constructor at 0x004CC060 selects UnitW or Zero and copies four floats with x87 loads and stores.
Its ten direct GOG calls include the blueprint rotation at +4 (0x00571F0A) and the face rotation reset
at node +0xF0 (0x0055E1D4). InitNode copies the former to node +0xE0 (0x0057223F). The linked build
resolves all ten calls, the 21 direct UnitW calls and the one Zero call to the corresponding helpers.
The Quaternion base class models the shared storage. Folded code alone cannot prove historical inheritance
or distinguish every use of Float4 from VectorUA4f.

## 3. The 3-vector API: what the callers really pass

The library names all of these Vector3::* (and Quaternion::*). The exe splits them by what reaches them
(callsites.py: every `call` to the address, the caller's frame alignment and the lea operands of its arguments):

Aligned-only (every engine caller aligns its frame with `and esp,-16`; no member argument at an offset that is not a
multiple of 16; the only unaligned callers are NxuStream2's own functions ICF-folded onto Cross/Scale3):

| function | address | call sites | unaligned callers |
|---|---|---|---|
| Vector3::Normalized | 0x00451A30 | 187 | 0 |
| Quaternion::RotateVector | 0x004CB6D0 | 84 | 0 |
| Quaternion::GetYAxis / GetXAxis / GetZAxis | 0x004CBD30 / 0x004CBCE0 / 0x004CBD80 | 22 / 10 / 3 | 0 |
| Vector3::Magnitude | 0x00451990 | 24 | 0 |
| Vector3::RotateAboutAxis | 0x0053DFA0 | 18 | 0 |
| Vector3::Cross | 0x00451AF0 | 28 | 0 engine (13 NXU folds) |
| Vector3::NormalizedOrXAxis | 0x004EDE50 | 4 | 0 |
| Vector3::ProjectOnto | 0x0076EA20 | 3 | 0 |

Further: callers read Normalized's / RotateVector's result back as an __m128 (`*(__m128 *)Vector3::Normalized(...)`,
PartyFollow, CContent_FMOD), and Normalized's fallback copies Vector3f::UnitX's 16-aligned static. These functions take
16-aligned 16-byte vectors; in our tree 129 of Normalized's calls already pass Math::Vector4f to a Vector4f overload, and
the rest pass Math::Vector4f through a cast (46) or locals spelled `__declspec(align(16)) Vector3` / `Vector3 &x =
(Vector3 &)vec4` (views of 16-byte objects).

12-byte (unaligned callers exist, see section 2): Equals 0x004D4EB0, NotEquals 0x004D4EF0, Zero 0x004D4F10,
ToAngle 0x004EE570, Elevation 0x004EE5A0, CopyXYZ 0x004D4580, AngleBetween 0x004D4C90 (members at +0xF0/+0x100/+0x110
in a frame that is not aligned), Quaternion::FromTo 0x004EDF80 (MeshParticle::GetOrientation, unaligned frame).

But the bodies say the parameter type is the 12-byte Vector3, not a 16-byte class: Quaternion::RotateVector 0x004CB6D0
ends with `mov [eax],ecx / mov [eax+4],edx / ... mov [eax+8],ecx`, a 12-byte member-wise copy of its local result into
*out (`*out = r` with Vector3 r and Vector3 *out MATCHes). A Math::Vector4f out would copy with Vector4f::operator=
(memcpy behind a self check) or, member by member, with fld/fstp; a Vector3f out with movaps. So the aligned-only API is
the Vector3 API, and its callers hand it 16-aligned 16-byte objects.

Can those objects be Vector3s by inheritance (Vector4f : Vector3, so that `Vector4f *` converts without a cast)?
Measured, no: a Vector4f that derives from Vector3 cannot keep the `__m128` member over x..w, and without that member
VC8 adds a /GS cookie to Vector4f::Cross 0x004CB510 and Quaternion::FromDirectionZUp 0x004CBDD0 (src/Core/Quaternion.cpp:
318 vs 292 bytes, 547 vs 522; `mov eax,[__security_cookie]` in the prologue). The same happens with a floats-only Vector4f
without a base (an __declspec(property) view standing in for v), so the __m128 member is original and the derivation is
ruled out. No conversion operator can turn a Vector4f * into a Vector3 *.

Decision: no API retyping. The 3-vector functions keep Vector3 (as the library has them, and as RotateVector's copy
proves); the Math::Vector4f / Vector3f -> Vector3 casts at their calls are how the original reached them from its 16-byte
vectors (a view the bytes require and the class layout cannot express). They are kept, and cleanup rounds should stop
listing them as fixable per file. (A retype of the aligned-only API to Math::Vector4f was drafted and dropped on this
evidence: RotateVector would no longer match without a cast inside it.)

Non-original pieces that stay for now (each removal adds casts at call sites, not removes them):
- Vector3Decl.h's second declarations of one exe function: Normalized(Math::Vector4f *, const Math::Vector4f *) and
  the by-value Normalized(const Vector3 &) (both 0x00451A30), Scale3's three forms (0x008D8B00), DivideScalar /
  FromSpherical / FromSphericalVector / ToSpherical spelled with Math::Vector4f; Quaternion.h's forceinline
  RotateVector(Math::Vector4f *, ...) wrapper (a cast pair). The original had one Vector3 signature each.

What this batch fixes instead (section 4): SSE views written through float pointers.

## 4. What this batch changed (commit b8969c9b52 on tc6/vector_family)

- mmview.py: `_mm_load_ps((float *)&E)` / `_mm_load_ps(&E.x)` -> `E.v` (`E.simd` for Vector3f), `_mm_store_ps(... , X)` as a
  statement -> `E.v = X`, pointer forms `P->v`. 134 candidate sites in 45 units; 57 kept (object fingerprint unchanged),
  77 change the unit's bytes and stay as intrinsics (the original used the intrinsic on the float pointer there).
- xview.py: `(float *)&E` / `(const float *)P` / reinterpret_cast forms on a vector-family object -> `&E.x` / `&P->x`.
  135 candidates in 40 units, 131 kept.
- Inventory (same 423 units): 1775 -> 1631 casts: Math::Vector4f* -> float* 136 -> 26, Vector3* -> float* 21 -> 4,
  VectorUA4f* -> float* 16 -> 6, Float4* -> float* 8 -> 2, PointUA4f* -> float* 1 -> 0.
- No header changed, so no declaration count moved.

## Vector3::Normalized has a by-value form (tc7/vector3decl, 2026-12-08)
Removing the by-value `Vector3f Normalized(const Vector3f &)` declaration (0x00451A30) is wrong. GeodesicSphere's
constructor 0x00A3CD60 builds each element of `static Vector3f s_icosahedronVertices[12]` in place: it sets the
element's init-guard bit and pushes the element's address (0xC4BF80, 0xC4BF90, ...) as the result, with a
Vector3f(a, b, c) input temporary. VC8 does that only for a function returning a 16-byte vector by value; a pointer-out
call always copies afterwards. SweepCollision 0x007E8C10, UpdateUmbraCamera 0x00466A20 and IsGentleTurn 0x00A4C140 show
the same by-value result slots. So the original had a by-value declaration at that address (its real signature, or a
by-value twin folded onto the pointer form). Keep it. Branch tc7/vector3decl (ce97c2818c) is not merged: 7 functions
still differ without it.
