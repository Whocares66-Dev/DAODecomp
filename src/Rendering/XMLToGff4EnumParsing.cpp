// The original translation unit of the object 0x00596980..0x005972D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/XMLToGff4Converter.h"
#include "ECBase/ECString.h"
#include "XML_Document_Node.h"
#include "WideStringStream.h"

extern ECBase::ECString g_emptyString;

// The literal is the caller's temporary (no /GS buffer cookie).
static __forceinline bool EqualsNoCase(ECBase::ECString *name, const ECBase::ECString &other)
{
    return name->EqualsNoCase(*(ECBase::ECString *)&other);
}

// FUNCTION: 0x00596980
int GraphicsStructures::XMLToGff4Converter::ParseExportControllerType(ECBase::ECString *name)
{
    ECBase::ECString *s = name;
    if (s->EqualsNoCase(L"Vector3"))
        return 0;
    if (s->EqualsNoCase(L"Vector4"))
        return 1;
    if (s->EqualsNoCase(L"Quaternion"))
        return 2;
    if (s->EqualsNoCase(L"Float32"))
        return 3;
    if (s->EqualsNoCase(L"Float64"))
        return 4;
    if (s->EqualsNoCase(L"Int32"))
        return 5;
    if (s->EqualsNoCase(L"Gob_Vector3"))
        return 6;
    if (s->EqualsNoCase(L"Gob_Vector4"))
        return 7;
    if (s->EqualsNoCase(L"Gob_Quaternion"))
        return 8;
    if (s->EqualsNoCase(L"Color4"))
        return 9;
    return s->EqualsNoCase(L"UInt32") ? 0xa : -1;
}

// FUNCTION: 0x00596AA0
int GraphicsStructures::XMLToGff4Converter::ParseEmitterType(void *name)
{
    return ((ECBase::ECString *)name)->EqualsNoCase(L"Explosion") != 0;
}

// FUNCTION: 0x00596AC0
unsigned char GraphicsStructures::XMLToGff4Converter::ParseFlipbookType(void *name)
{
    ECBase::ECString *s = (ECBase::ECString *)name;
    unsigned char r = 0;
    if (s->EqualsNoCase(L"ContactSheet"))
    {
        r = 1;
    }
    else if (s->EqualsNoCase(L"Volume"))
    {
        r = 2;
    }
    return r;
}

// FUNCTION: 0x00596B00
int GraphicsStructures::XMLToGff4Converter::ParseOrientationBehavior(void *name)
{
    ECBase::ECString *s = (ECBase::ECString *)name;
    if (s->EqualsNoCase(L"None"))
        return 0;
    if (s->EqualsNoCase(L"BillboardToEmitterZ"))
        return 1;
    if (s->EqualsNoCase(L"BillboardToWorldZ"))
        return 2;
    if (s->EqualsNoCase(L"AlignedToParticleDirection"))
        return 3;
    return s->EqualsNoCase(L"AlignedToWorldZ") ? 4 : 0;
}

// FUNCTION: 0x00596B80
int GraphicsStructures::XMLToGff4Converter::ParseParticleInheritance(void *name)
{
    ECBase::ECString *s = (ECBase::ECString *)name;
    if (s->EqualsNoCase(L"None"))
        return 0;
    if (s->EqualsNoCase(L"InheritFromEmitter"))
        return 1;
    if (s->EqualsNoCase(L"InheritFromParent"))
        return 2;
    if (s->EqualsNoCase(L"InheritFromObjectBase"))
        return 3;
    if (s->EqualsNoCase(L"InheritFromParentToolsetHack"))
        return 4;
    return s->EqualsNoCase(L"InheritFromObjectBaseToolsetHack") ? 5 : 0;
}

// FUNCTION: 0x00596C20
int GraphicsStructures::XMLToGff4Converter::ParseCollisionObjectType(const ECBase::ECString &staticValue,
                                                                     const ECBase::ECString &kinematicValue)
{
    ECBase::ECString *s = &const_cast<ECBase::ECString &>(staticValue);
    if (s->EqualsNoCase(L"true") != 0)
    {
        return 2;
    }
    ECBase::ECString *k = &const_cast<ECBase::ECString &>(kinematicValue);
    char r = k->EqualsNoCase(L"true");
    return (r != 0) ? 1 : 0;
}

// FUNCTION: 0x00596C60
int GraphicsStructures::XMLToGff4Converter::ParseShapeType(ECBase::ECString *typeName)
{
    ECBase::ECString *s = typeName;
    if (s->EqualsNoCase(L"Box"))
        return 2;
    if (s->EqualsNoCase(L"Capsule"))
        return 3;
    if (s->EqualsNoCase(L"Sphere"))
        return 1;
    if (s->EqualsNoCase(L"Mesh"))
        return 5;
    return s->EqualsNoCase(L"Convex") ? 4 : -1;
}

// FUNCTION: 0x00596CF0
int GraphicsStructures::XMLToGff4Converter::ParseJointType(ECBase::ECString *typeName)
{
    ECBase::ECString *s = typeName;
    if (s->EqualsNoCase(L"Cylindrical"))
    {
        return 0;
    }
    if (s->EqualsNoCase(L"6DOF"))
    {
        return 1;
    }
    if (s->EqualsNoCase(L"Distance"))
    {
        return 2;
    }
    if (s->EqualsNoCase(L"Fixed"))
    {
        return 3;
    }
    if (s->EqualsNoCase(L"PointInPlane"))
    {
        return 4;
    }
    if (s->EqualsNoCase(L"PointOnLine"))
    {
        return 5;
    }
    if (s->EqualsNoCase(L"Prismatic"))
    {
        return 6;
    }
    if (s->EqualsNoCase(L"Pulley"))
    {
        return 7;
    }
    if (s->EqualsNoCase(L"Revolute"))
    {
        return 8;
    }
    return s->EqualsNoCase(L"Spherical") ? 9 : -1;
}

// FUNCTION: 0x00596DF0
int GraphicsStructures::XMLToGff4Converter::ParseClothAttachmentType(void *typeName)
{
    ECBase::ECString *s = (ECBase::ECString *)typeName;
    if (s->EqualsNoCase(L"CollidingShapes"))
    {
        return 1;
    }
    if (s->EqualsNoCase(L"Shape"))
    {
        return 2;
    }
    return s->EqualsNoCase(L"Vertex") ? 3 : 0;
}

// FUNCTION: 0x00596E40
int GraphicsStructures::XMLToGff4Converter::ParseCollisionGroup(const ECBase::ECString &groupName)
{
    ECBase::ECString &name = const_cast<ECBase::ECString &>(groupName);
    bool b;
    {
        b = name.EqualsNoCase("None");
    }
    if (b)
    {
        return 0;
    }
    {
        b = name.EqualsNoCase("Particles");
    }
    if (b)
    {
        return 1;
    }
    {
        b = name.EqualsNoCase("Cloth");
    }
    if (b)
    {
        return 2;
    }
    {
        b = name.EqualsNoCase("Creatures");
    }
    if (b)
    {
        return 3;
    }
    {
        b = name.EqualsNoCase("Controllers");
    }
    return b ? 4 : 0;
}

// FUNCTION: 0x00597000
int GraphicsStructures::XMLToGff4Converter::ParseEmitterAttachmentType(ECBase::ECString *name)
{
    bool bVar1;
    bVar1 = EqualsNoCase(name, "AllShapes");
    if (bVar1)
    {
        return 1;
    }
    bVar1 = EqualsNoCase(name, "Node");
    if (bVar1)
    {
        return 2;
    }
    bVar1 = EqualsNoCase(name, "Shape");
    if (bVar1)
    {
        return 3;
    }
    bVar1 = EqualsNoCase(name, "ParentCrust");
    return bVar1 ? 4 : 1;
}

// ---- from g5.cpp

// FUNCTION: 0x00597170
void GraphicsStructures::XMLToGff4Converter::ReadXMLVertexData(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef)
{
    ECBase::ECString trimmed = xmlNode->GetText().Trim(L" \t\n");
    ParseFloatListText(trimmed, &v05c);
    f9c = true;
}

// FUNCTION: 0x00597220
void GraphicsStructures::XMLToGff4Converter::ReadXMLIndexData(XML_Document_Node *xmlNode, Gff4::FlatRef *flatRef)
{
    ECBase::ECString trimmed = xmlNode->GetText().Trim(L" \t\n");
    ParseIntListText(trimmed, &v06c);
    f9d = true;
}
