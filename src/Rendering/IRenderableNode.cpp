#include "PCH/GraphicsPCH.h"
#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/ObjectNode.h"
#include "Renderer/UmbraBinding.h"
#include "Umbra/OBBModel.h"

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
    Renderer::UmbraBinding *binding = umbraBlock;
    if (binding != 0)
    {
        Umbra::Object *object = binding->object;
        Umbra::Object *secondary = binding->shadowObject;
        unsigned int newFlags = flags;
        if (MaskedFlagsDiffer(0x400, oldFlags, newFlags) || MaskedFlagsDiffer(0x100, oldFlags, newFlags) ||
            MaskedFlagsDiffer(0x200, oldFlags, newFlags))
        {
            bool visible = true;
            if (newFlags & 0x700)
            {
                visible = false;
            }
            object->set(Umbra::Object::Enabled, visible);
            if (secondary != 0)
            {
                secondary->set(Umbra::Object::Enabled, visible);
            }
        }
        if (binding->enabled)
        {
            newFlags = flags;
            if (MaskedFlagsDiffer(0x10, oldFlags, newFlags))
            {
                object->set(Umbra::Object::Occluder, (newFlags & 0x10) == 0);
            }
        }
    }
    stamp = -1;
}
} // namespace Graphics

// FUNCTION: 0x0053AE30
Graphics::IRenderableNode::~IRenderableNode()
{
    Renderer::UmbraBinding *binding = umbraBlock;
    if (binding != 0)
    {
        Umbra::ReferenceCount *object = binding->object;
        if (object != 0)
        {
            void *userPointer = object->getUserPointer();
            operator delete(userPointer);
            object->setUserPointer(0);
            object->release();
        }
        if (binding->shadowObject != 0)
        {
            void *userPointer = binding->shadowObject->getUserPointer();
            if (userPointer != 0)
                operator delete(userPointer);
            binding->shadowObject->release();
            binding->shadowObject = 0;
        }
        if (binding->model != 0)
            binding->model->release();
        delete binding;
    }
    umbraBlock = 0;
}
