#include "GraphicsStructures/Object.h"
// RemoteMaterial.h carries a private std::wstring: kept apart from the real one.
#define wstring RemoteMaterialWString
#include "GraphicsStructures/RemoteMaterial.h"  // verified class header (tools/adopt.py)
#undef wstring

// FUNCTION: 0x00543EB0
void GraphicsStructures::Object::ResetRemoteMaterial()
{
    RemoteMaterial* m = remoteMaterial;
    if (m == 0) {
        return;
    }
    // the blueprint's remote-material defaults (ObjectBlueprint has no header yet): enabled +0x90, fresnel falloff
    // +0x94, tint +0xA0, alpha +0xCC
    if (((char*)blueprint.Get())[0x90] == 0) {
        return;
    }
    Math::Vector4f v(0.0f, 0.0f, 0.0f, 1.0f);
    v = *(const Math::Vector4f*)((char*)blueprint.Get() + 0xa0);
    m->tint = v;
    remoteMaterial->fresnelFalloff = *(float*)((char*)blueprint.Get() + 0x94);
    remoteMaterial->alpha = *(float*)((char*)blueprint.Get() + 0xcc);
}
