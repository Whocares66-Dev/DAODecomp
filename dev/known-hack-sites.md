# Known hack sites that cannot go yet

Each entry: where, why it is needed, what removes it.

## SelectionBox::CreateGraphics 0x00555000: LiteralWString storage
- Site: src/Rendering/SelectionBox.cpp, `LiteralWString` (an `unsigned storage[7]` holding a placement-built ECString) and the `(ECBase::ECString *)name.storage` cast in CreateGraphics.
- Why: with a real `ECBase::ECString` local the function gets a /GS security cookie (428 bytes against the original 424; the cookie load/xor/store lines are the whole difference, plus the shifted frame). A placement-new variant with a pointer local is 430 bytes. The original builds an ECString on the stack with no cookie, and the reason is not found.
- Removed by: finding why the original frame has no cookie around an ECString local (check how other original functions with ECString locals are protected), then using a plain `ECBase::ECString name(L"ScreenSpace")`.

## Float4 vs VectorUA4f (two casts)
- Sites: src/Rendering/Morph.cpp `Morph::NodeInfo::ApplyMaterialParams` (reinterpret_cast of the `Map<unsigned,Float4>` value to `const VectorUA4f &` for `MaterialObjectInstance::SetParameter`); src/Rendering/ObjectNode_GetWorldRotation.cpp `ObjectNode::GetOrCreateVector4ArrayParameter` (reinterpret_cast of a local `ECDynArray<Float4>` to `ECDynArray<VectorUA4f> *`).
- Why: both types are 16-byte unaligned vectors and the constructor 0x004D4DD0 is shared, so they are most likely one type in the exe. The address library names the Float4 symbols at fixed addresses: std::vector<Float4>::resize 0x0046C420, Float4::Zero 0x004D4E50, Map<unsigned,Float4>::Map 0x005010F0, and others. A typedef now would make daocheck report name mismatches. A temporary VectorUA4f instead of the cast adds a 16-byte local and breaks the match (Morph: 518 bytes differ).
- Removed by: the address-library owner renaming those Float4 entries to the VectorUA4f names, then `typedef VectorUA4f Float4` (or the reverse); both casts then go.

## Vector3::CopyXYZ(const void *)
- Callers (about 50) pass Vector3, Vector3f, Vector4f, float arrays and record fields; one float-triple type needs those types unified first.
