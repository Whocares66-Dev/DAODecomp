#include "ECBase/ECString.h"

namespace GraphicsStructures
{
int __stdcall ParseExportControllerType(void *name);
}

// FUNCTION: 0x00596980
int __stdcall GraphicsStructures::ParseExportControllerType(void *name)
{
    ECBase::ECString *s = (ECBase::ECString *)name;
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

namespace GraphicsStructures
{
int __stdcall ParseShapeType(void *typeName);
}

// FUNCTION: 0x00596C60
int __stdcall GraphicsStructures::ParseShapeType(void *typeName)
{
    ECBase::ECString *s = (ECBase::ECString *)typeName;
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

namespace GraphicsStructures
{
int __stdcall ParseJointType(void *typeName);
}

// FUNCTION: 0x00596CF0
int __stdcall GraphicsStructures::ParseJointType(void *typeName)
{
    ECBase::ECString *s = (ECBase::ECString *)typeName;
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

namespace GraphicsStructures
{
int __stdcall ParseClothAttachmentType(void *typeName);
}

// FUNCTION: 0x00596DF0
int __stdcall GraphicsStructures::ParseClothAttachmentType(void *typeName)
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

// Candidate for 0x00597000 GraphicsStructures::ParseEmitterAttachmentType.

namespace GraphicsStructures
{
int __stdcall ParseEmitterAttachmentType(void *name);
}

// The literal is the caller's temporary (no /GS buffer cookie).
static __forceinline bool EqualsNoCase(ECBase::ECString *name, const ECBase::ECString &other)
{
    return name->EqualsNoCase(*(ECBase::ECString *)&other);
}

// FUNCTION: 0x00597000
int __stdcall GraphicsStructures::ParseEmitterAttachmentType(void *name)
{
    bool bVar1;
    bVar1 = EqualsNoCase((ECBase::ECString *)name, "AllShapes");
    if (bVar1)
    {
        return 1;
    }
    bVar1 = EqualsNoCase((ECBase::ECString *)name, "Node");
    if (bVar1)
    {
        return 2;
    }
    bVar1 = EqualsNoCase((ECBase::ECString *)name, "Shape");
    if (bVar1)
    {
        return 3;
    }
    bVar1 = EqualsNoCase((ECBase::ECString *)name, "ParentCrust");
    return bVar1 ? 4 : 1;
}

namespace GraphicsStructures
{
int __stdcall ParseNodeType(const ECBase::ECString &name);
}
// FUNCTION: 0x00597530
int __stdcall GraphicsStructures::ParseNodeType(const ECBase::ECString &nodeName)
{
    ECBase::ECString *name = &const_cast<ECBase::ECString &>(nodeName);
    if (name->EqualsNoCase(L"ModelHierarchy"))
        return 1;
    if (name->EqualsNoCase(L"NodeMesh") || name->EqualsNoCase(L"MeshHierarchy"))
        return 2;
    if (name->EqualsNoCase(L"Node") || name->EqualsNoCase(L"BoneHierarchy"))
        return 3;
    if (name->EqualsNoCase(L"NodePointLight") || name->EqualsNoCase(L"NodeLightHierarchy"))
        return 4;
    if (name->EqualsNoCase(L"NodeAmbientLight"))
        return 5;
    if (name->EqualsNoCase(L"NodeLightProbe"))
        return 6;
    if (name->EqualsNoCase(L"NodeEmitter"))
        return 7;
    if (name->EqualsNoCase(L"AgeMap"))
        return 8;
    if (name->EqualsNoCase(L"AgeMapElement"))
        return 9;
    if (name->EqualsNoCase(L"SpawnVolume"))
        return 10;
    if (name->EqualsNoCase(L"Flipbook"))
        return 11;
    if (name->EqualsNoCase(L"SplatParticle"))
        return 32;
    if (name->EqualsNoCase(L"EmitterAttachments"))
        return 12;
    if (name->EqualsNoCase(L"EmitterAttachment"))
        return 13;
    if (name->EqualsNoCase(L"NodeTerrain"))
        return 14;
    if (name->EqualsNoCase(L"NodeCloth"))
        return 15;
    if (name->EqualsNoCase(L"MeshGroup"))
        return 16;
    if (name->EqualsNoCase(L"ClothAttachments"))
        return 17;
    if (name->EqualsNoCase(L"Attachment"))
        return 18;
    if (name->EqualsNoCase(L"VertexMasses"))
        return 19;
    if (name->EqualsNoCase(L"VertexFlags"))
        return 20;
    if (name->EqualsNoCase(L"Translation"))
        return 21;
    if (name->EqualsNoCase(L"Rotation"))
        return 22;
    if (name->EqualsNoCase(L"Scale"))
        return 31;
    if (name->EqualsNoCase(L"Attribute"))
        return 23;
    if (name->EqualsNoCase(L"Export"))
        return 24;
    if (name->EqualsNoCase(L"BoundingBox"))
        return 25;
    if (name->EqualsNoCase(L"Data"))
        return 26;
    if (name->EqualsNoCase(L"NodeCrustHierarchy"))
        return 27;
    if (name->EqualsNoCase(L"NodeUsePoint"))
        return 28;
    if (name->EqualsNoCase(L"NodeSnaptoPoint"))
        return 29;
    return name->EqualsNoCase(L"NodeEmitterTarget") ? 30 : 0;
}
