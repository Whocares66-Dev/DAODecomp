#pragma once

#include "General/SafePointerList.h"

namespace Renderer
{
class ObjectNodeLightReference : public General::SafePointerList<Renderer::ObjectNodeLightReference>
{
  public:
    ObjectNodeLightReference(int p);
    virtual ~ObjectNodeLightReference();
    int unk18;
};
} // namespace Renderer
