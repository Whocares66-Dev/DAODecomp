#include "../../include/GraphicsStructures/RemoteMaterial.h"

// From src/Rendering/0x00542630_GraphicsStructures_RemoteMaterial_GetChannelField.cpp
// FUNCTION: 0x00542630
void* GraphicsStructures::RemoteMaterial::GetChannelField(int id)
{
    void* result = 0;
    switch (id) {
    case 0x21:
        return this;
    case 0x22:
        return &this->fresnelFalloff;
    case 0x23:
        result = &this->alpha;
        break;
    }
    return result;
}

// From src/Rendering/0x00542F70_GraphicsStructures_RemoteMaterial_RemoteMaterial.cpp
// FUNCTION: 0x00542F70
GraphicsStructures::RemoteMaterial::RemoteMaterial(GraphicsStructures::Object* ownerObject, const void* decalName, const void* tint, float fresnelFalloff, bool invertFresnel, float alpha)
    : tint(*(const Math::Vector4f*)tint), decalName(*(const std::wstring*)decalName)
{
    this->fresnelFalloff = fresnelFalloff;
    this->alpha = alpha;
    this->invertFresnel = invertFresnel;
    this->owner = ownerObject;
}

