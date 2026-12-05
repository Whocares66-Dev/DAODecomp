#include "PCH/GraphicsPCH.h"
#include "ECBase/ECString.h"
#include "GraphicsStructures/XMLToGff4Converter.h"

// The literal is the caller's temporary (no /GS buffer cookie).
static __forceinline bool EqualsNoCase(ECBase::ECString *name, const ECBase::ECString &other)
{
    return name->EqualsNoCase(*(ECBase::ECString *)&other);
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
