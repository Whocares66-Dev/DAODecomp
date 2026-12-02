#include "GraphicsStructures/ObjectNodeLightProbe.h"

#include "Graphics/Texture.h"
#include "Resources.h"
#include "TexManager/TextureManager.h"
#include "WideStringStream.h"
#include <intrin.h>
#include <new>

extern unsigned int DAT_00AF046C;

// The executable calls the float extractor out of line at 0x00454300.
template <> std::wistream &std::wistream::operator>>(float &value);

// FUNCTION: 0x0055F2E0
void *__cdecl GraphicsStructures::ObjectNodeLightProbeBlueprint::ConstructNode(void *memory, void *owner,
                                                                               void *blueprint)
{
    return new (memory) ObjectNodeLightProbe((Object *)owner, (ObjectNodeBlueprint *)blueprint);
}

namespace GraphicsStructures
{
static __forceinline float *GetZeroVector4()
{
    static Math::Vector4f s_zero(0.0f, 0.0f, 0.0f, 0.0f);
    return &s_zero.x;
}
} // namespace GraphicsStructures
