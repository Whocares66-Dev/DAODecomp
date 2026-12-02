#pragma once

#include "General/SafePointerList.h"

namespace GraphicsStructures
{
class ObjectNodeLight;
}
namespace Renderer
{
class ObjectNodeLightReference : public General::SafePointerList<Renderer::ObjectNodeLightReference>
{
  public:
    ObjectNodeLightReference(int p);
    virtual ~ObjectNodeLightReference();
    union {
        int unk18;
        GraphicsStructures::ObjectNodeLight *node; // +0x18, the light (LightState::Fill 0x0046B260)
    };
};
} // namespace Renderer
