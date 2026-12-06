// The original translation unit of the object 0x0055F1E0..0x0055F460 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ObjectNodePointLight.h"
#include "Animation/RandomWaveController.h"
#include <new>
#include "GraphicsStructures/ObjectNodeAmbientLight.h"
#include "GraphicsStructures/ObjectNodeLightProbe.h"
#include "Graphics/Texture.h"
#include "Resources.h"
#include "TexManager/TextureManager.h"
#include "WideStringStream.h"
#include <intrin.h>
#include "GraphicsStructures/ZeroVector4.h"

extern const unsigned int DAT_00AF046C;

#include "ECBase/ECString.h"
#include "Math/Vector4f.h"

// FUNCTION: 0x0055F1E0
void GraphicsStructures::ObjectNodePointLightBlueprint::GetMemoryFootprint(int *outBytes, int *outSecondBytes)
{
    int *p1 = outBytes;
    int *p2 = outSecondBytes;
    *p1 = 0;
    *p2 = 0;
    *p1 += sizeof(ObjectNodePointLightBlueprint);
    ObjectNodeBlueprint::GetMemoryFootprint((int *)&outBytes, (int *)&outSecondBytes);
    *p1 += (int)outBytes;
    *p2 += (int)outSecondBytes;
}

// FUNCTION: 0x0055F220
void *__cdecl GraphicsStructures::ObjectNodePointLightBlueprint::ConstructNode(void *memory, void *owner,
                                                                               void *blueprint)
{
    return new (memory) ObjectNodePointLight((Object *)owner, (ObjectNodeBlueprint *)blueprint);
}

// FUNCTION: 0x0055F280
void *__cdecl GraphicsStructures::ObjectNodeAmbientLightBlueprint::ConstructNode(void *memory, void *owner,
                                                                                 void *blueprint)
{
    return new (memory)
        ObjectNodeAmbientLight(static_cast<Object *>(owner), static_cast<ObjectNodeBlueprint *>(blueprint));
}

// FUNCTION: 0x0055F2E0
void *__cdecl GraphicsStructures::ObjectNodeLightProbeBlueprint::ConstructNode(void *memory, void *owner,
                                                                               void *blueprint)
{
    return new (memory) ObjectNodeLightProbe((Object *)owner, (ObjectNodeBlueprint *)blueprint);
}

// The header's inline GetZeroVector4, emitted here out of line.
// FUNCTION: 0x0055F340 GraphicsStructures::GetZeroVector4
extern __declspec(selectany)
const Math::Vector4f *(__cdecl *const g_getZeroVector4)() = &GraphicsStructures::GetZeroVector4;

// FUNCTION: 0x0055F380
GraphicsStructures::ObjectNodePointLightBlueprint::ObjectNodePointLightBlueprint() : color(0.0f, 0.0f, 0.0f, 0.0f)
{
    radius = 0.0f;
    affectDomain = 0;
    flicker[0] = 0.0f;
    isStatic = false;
    version = false;
    flicker[1] = 1.0f;
    useVariationTint = false;
    flicker[2] = 0.0f;
}

// FUNCTION: 0x0055F3E0
unsigned GraphicsStructures::ObjectNodePointLightBlueprint::GetNodeSize()
{
    return sizeof(ObjectNodePointLight);
}

// FUNCTION: 0x0055F3F0
unsigned char GraphicsStructures::ObjectNodePointLightBlueprint::GetUseVariationTint()
{
    return useVariationTint;
}

// FUNCTION: 0x0055F400
GraphicsStructures::ObjectNodePointLightBlueprint::~ObjectNodePointLightBlueprint()
{
}

// FUNCTION: 0x0055F410
GraphicsStructures::ObjectNodeAmbientLightBlueprint::ObjectNodeAmbientLightBlueprint() : color(0.0f, 0.0f, 0.0f, 0.0f)
{
}

// FUNCTION: 0x0055F440
unsigned GraphicsStructures::ObjectNodeAmbientLightBlueprint::GetNodeSize()
{
    return sizeof(ObjectNodeAmbientLight);
}

// FUNCTION: 0x0055F450
GraphicsStructures::ObjectNodeAmbientLightBlueprint::~ObjectNodeAmbientLightBlueprint()
{
}

// Overrides with the same code as a sibling class's (the linker folded each pair).
namespace GraphicsStructures
{
using namespace Graphics;
void GraphicsStructures::ObjectNodeAmbientLightBlueprint::GetMemoryFootprint(int *size, int *extra)
{
    int a;
    int b;
    *size = 0;
    *extra = 0;
    *size += 0x150;
    ObjectNodeBlueprint::GetMemoryFootprint(&a, &b);
    *size += a;
    *extra += b;
}

} // namespace GraphicsStructures
