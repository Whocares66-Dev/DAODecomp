#pragma once

#include "GraphicsStructures/Object.h"

namespace Animation
{
inline GraphicsStructures::Object *ModelObject(Graphics::IBaseObject *model)
{
    return static_cast<GraphicsStructures::Object *>(model);
}
} // namespace Animation
