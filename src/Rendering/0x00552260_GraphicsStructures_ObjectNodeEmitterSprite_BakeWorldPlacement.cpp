#include "GraphicsStructures/ObjectNodeEmitterSprite.h"

// FUNCTION: 0x00552260
template<>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::BakeWorldPlacement()
{
    float inv;
    Math::Vector4f c;
    Math::Vector4f p;
    float zero = 0.0f;
    p.x = zero;
    p.y = zero;
    p.z = zero;
    p.w = 1.0f;
    GetWorldTranslation((float*)&p);
    if (p.w != 0.0f) {
        inv = 1.0f / p.w;
    } else {
        inv = 1.0f;
    }
    c.x = inv * p.x;
    c.y = (volatile float&)p.y * inv;
    c.z = inv * p.z;
    previousWorldPosition.v = c.v;
    worldPosition.v = c.v;
    int count = children.InlineSize();
    for (int i = 0; i < count; ++i) {
        children[i]->BakeWorldPlacement();
    }
    baked = true;
}