#include "PCH/GraphicsPCH.h"
#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/ObjectNode.h"
#include "Renderer/EclipseUmbraScene.h"
#include "Umbra/ReferenceCount.h"

bool __cdecl MaskedFlagsDiffer(unsigned int mask, unsigned int a, unsigned int b);

// FUNCTION: 0x0053AD20
bool __cdecl MaskedFlagsDiffer(unsigned int mask, unsigned int a, unsigned int b)
{
    return (mask & a) != (mask & b);
}

namespace Graphics
{
// FUNCTION: 0x0053AD40
void IRenderableNode::SyncUmbraProperties(unsigned int oldFlags)
{
    Renderer::UmbraBinding *binding = static_cast<Renderer::UmbraBinding *>(umbraBlock);
    if (binding != 0)
    {
        Umbra::Object *object = binding->object;
        Umbra::Object *secondary = reinterpret_cast<Umbra::Object *>(binding->ref4);
        unsigned int newFlags = flags;
        if (MaskedFlagsDiffer(0x400, oldFlags, newFlags) || MaskedFlagsDiffer(0x100, oldFlags, newFlags) ||
            MaskedFlagsDiffer(0x200, oldFlags, newFlags))
        {
            bool visible = true;
            if (newFlags & 0x700)
            {
                visible = false;
            }
            object->set(0, visible);
            if (secondary != 0)
            {
                secondary->set(0, visible);
            }
        }
        if (binding->enabled)
        {
            newFlags = flags;
            if (MaskedFlagsDiffer(0x10, oldFlags, newFlags))
            {
                object->set(8, (bool)(~(newFlags >> 4) & 1));
            }
        }
    }
    stamp = -1;
}
} // namespace Graphics

// FUNCTION: 0x0053AE30
Graphics::IRenderableNode::~IRenderableNode()
{
    Renderer::UmbraBinding *binding = static_cast<Renderer::UmbraBinding *>(umbraBlock);
    if (binding != 0)
    {
        Umbra::ReferenceCount *object = reinterpret_cast<Umbra::ReferenceCount *>(binding->object);
        if (object != 0)
        {
            void *userPointer = object->getUserPointer();
            operator delete(userPointer);
            object->setUserPointer(0);
            object->release();
        }
        if (binding->ref4 != 0)
        {
            void *userPointer = binding->ref4->getUserPointer();
            if (userPointer != 0)
                operator delete(userPointer);
            binding->ref4->release();
            binding->ref4 = 0;
        }
        if (binding->ref8 != 0)
            binding->ref8->release();
        delete binding;
    }
    umbraBlock = 0;
}
