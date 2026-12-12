#pragma once

namespace Umbra
{
class Object;
class OBBModel;
} // namespace Umbra

namespace Renderer
{
struct UmbraBinding
{
    UmbraBinding() : object(0), shadowObject(0), model(0), enabled(false)
    {
    }
    Umbra::Object *object;
    Umbra::Object *shadowObject; // +0x04, in the shadow cell
    Umbra::OBBModel *model;      // +0x08, owned when the node supplies its own bounds
    bool enabled;                // +0x0C
};
} // namespace Renderer
