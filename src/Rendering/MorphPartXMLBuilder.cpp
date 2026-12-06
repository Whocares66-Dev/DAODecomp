// The original translation unit of the object 0x00587D50..0x00587F90 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/MorphPartXMLBuilder.h"
#include "GraphicsStructures/MaterialObjectInstancePropertiesBuilder.h"
#include "Gff4/StructReader.h"

// From
// src/Rendering/0x00587D50_GraphicsStructures_MorphPartXMLBuilder_MorphPartXMLBuilder.cpp
// FUNCTION: 0x00587D50
GraphicsStructures::MorphPartXMLBuilder::MorphPartXMLBuilder()
{
}

// From
// src/Rendering/0x00587DB0_GraphicsStructures_MorphPartXMLBuilder_MorphPartXMLBuilder.cpp
// FUNCTION: 0x00587DB0
GraphicsStructures::MorphPartXMLBuilder::~MorphPartXMLBuilder()
{
}

// From
// src/Rendering/0x00587E30_GraphicsStructures_MaterialObjectInstancePropertiesBuilder_MaterialObjectInstanc.cpp
// FUNCTION: 0x00587E30
GraphicsStructures::MaterialObjectInstancePropertiesBuilder::~MaterialObjectInstancePropertiesBuilder()
{
}

// FUNCTION: 0x00587F00
namespace Gff4
{
inline __declspec(noinline) float *CopyFloatVector3(float *__restrict dst, const void *base, int offset)
{
    const char *b = (const char *)base;
    dst[0] = *(const float *)(b + offset);
    dst[1] = *(const float *)(b + offset + 4);
    dst[2] = *(const float *)(b + offset + 8);
    return dst;
}
} // namespace Gff4

// From src/Resources/0x00587F20_Gff4_StructReader_ReadFloatVector3.cpp
// FUNCTION: 0x00587F20
inline __declspec(noinline) void *Gff4::StructReader::ReadFloatVector3(void *outVector3, const void *valueRef,
                                                                       const float *defaultValue)
{
    if (valueRef != 0)
    {
        unsigned int local[2];
        int *p = (int *)GetQword_0x0(local);
        int q = *p;
        int base = q + *(int *)(q + 0x18);
        int *ref = (int *)valueRef;
        int offset = (int)dataPtr + ref[2] - base;
        CopyFloatVector3((float *)outVector3, (const void *)base, offset);
        return outVector3;
    }
    ((float *)outVector3)[0] = defaultValue[0];
    ((float *)outVector3)[1] = defaultValue[1];
    ((float *)outVector3)[2] = defaultValue[2];
    return outVector3;
}

// Kept: the exe's shape is plain definitions, but src/World/CRoom.cpp still defines inline COMDAT copies of the same
// signatures, so strong definitions would be duplicate symbols.
void dao_emit_MorphPartXMLBuilder_comdats(Gff4::StructReader *r, void *out, const void *vref, const float *def)
{
    r->ReadFloatVector3(out, vref, def);
}
