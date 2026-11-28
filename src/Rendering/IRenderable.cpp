#include "Graphics/IRenderable.h"
#include "Graphics/IRenderableNode.h"
#include "Renderer/EclipseUmbraScene.h"
#include "Umbra/ReferenceCount.h"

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

// From src/Rendering/0x00542C60_Graphics_IRenderable_IRenderable.cpp
// FUNCTION: 0x00542C60
Graphics::IRenderable::~IRenderable()
{
}
