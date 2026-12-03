#pragma once
// GraphicsStructures::ClothAttachment: one attachment of a cloth node, the
// element of ClothDescription::attachments (+0xD8). 0x38 bytes:
// ModelHierarchyReader::ReadClothAttachment 0x0058F3E0 clears 0x38 bytes of
// its local before filling it from the GFF fields its writer
// XMLToGff4Converter::ReadXMLClothAttachment 0x005A4770 stores (Type 0x1851,
// TwoWayAttachment 0x1853, TearableAttachment 0x1854, ShapeName 0x1855,
// VertexID 0x1856, LocalPos 0x1857), then push_back 0x0058E170 copies it.
// No constructor of its own: 0x0058F3E0 constructs only the string (0x004C0D90)
// and copy-constructs the position in place (0x004621A0). Its copy
// constructor's code is the one at 0x0058C230 (the library names it
// ModelNodeRecord's, a class of the same layout), which copies the position
// through the 16-byte copy at 0x00933D70.
#include "ECBase/ECString.h"
#include "Math/VectorUA4f.h"
#include <stddef.h>

namespace GraphicsStructures
{
class ClothAttachment
{
  public:
    ClothAttachment() : localPos(Math::VectorUA4f::Uninitialized)
    {
    }
    unsigned int type;          // +0x0: ParseClothAttachmentType's value
    unsigned int flags;         // +0x4: bit 0 two-way, bit 1 tearable
    ECBase::ECString shapeName; // +0x8 (types 2 and 3)
    unsigned int vertexId;      // +0x24 (type 3)
    Math::VectorUA4f localPos;  // +0x28 (type 3; w = 1): no constructor call in 0x0058F3E0
};
} // namespace GraphicsStructures
typedef char GraphicsStructures__ClothAttachment_size[sizeof(GraphicsStructures::ClothAttachment) == 0x38 ? 1 : -1];
typedef char
    GraphicsStructures__ClothAttachment_o24[offsetof(GraphicsStructures::ClothAttachment, vertexId) == 0x24 ? 1 : -1];
typedef char
    GraphicsStructures__ClothAttachment_o28[offsetof(GraphicsStructures::ClothAttachment, localPos) == 0x28 ? 1 : -1];
