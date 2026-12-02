// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GRenderer.h"
#include "gfx/GTLTypes.h"
#include "GTextureImplNode.h"

typedef GTL::garray<GTexture::ChangeHandler *> TextureChangeHandlers;

// FUNCTION: 0x00A275F0 GTexture::~GTexture
#pragma inline_depth(0)
void EmitGTextureDestructor(GTexture *texture)
{
    texture->GTexture::~GTexture();
}
#pragma inline_depth()

// FUNCTION: 0x00A27620
void GTexture::CallOnChange(int event)
{
    GRenderer *renderer = GetRenderer();
    const GTextureImplNode *node = static_cast<const GTextureImplNode *>(this);
    const ChangeHandler::EventType change = static_cast<ChangeHandler::EventType>(event);
    if (node->unk14)
    {
        const TextureChangeHandlers *handlers = reinterpret_cast<const TextureChangeHandlers *>(node->unk18);
        for (UPInt i = 0; i < handlers->size(); ++i)
        {
            (*handlers)[i]->OnChange(renderer, change);
            // A callback can change the handler storage.
            handlers = reinterpret_cast<const TextureChangeHandlers *>(node->unk18);
        }
    }
    else if (node->unk18)
    {
        reinterpret_cast<ChangeHandler *>(node->unk18)->OnChange(renderer, change);
    }
}

// FUNCTION: 0x00A27680
bool GTexture::CallRecreate()
{
    GRenderer *renderer = GetRenderer();
    const GTextureImplNode *node = static_cast<const GTextureImplNode *>(this);
    if (node->unk14)
    {
        const TextureChangeHandlers *handlers = reinterpret_cast<const TextureChangeHandlers *>(node->unk18);
        for (UPInt i = 0; i < handlers->size(); ++i)
        {
            if ((*handlers)[i]->Recreate(renderer))
                return true;
            handlers = reinterpret_cast<const TextureChangeHandlers *>(node->unk18);
        }
    }
    else if (node->unk18 && reinterpret_cast<ChangeHandler *>(node->unk18)->Recreate(renderer))
    {
        return true;
    }
    return false;
}

// The first handler is stored directly; the second turns the storage into an
// array (the exe pushes the new handler twice there).
// FUNCTION: 0x00A27730
void GTextureImplNode::AddChangeHandler(ChangeHandler *handler)
{
    if (unk18)
    {
        if (!unk14)
        {
            TextureChangeHandlers *handlers = new TextureChangeHandlers;
            unk18 = reinterpret_cast<int>(handlers);
            if (!handlers)
                return;
            handlers->push_back(handler);
            unk14 = true;
        }
        reinterpret_cast<TextureChangeHandlers *>(unk18)->push_back(handler);
    }
    else
        unk18 = reinterpret_cast<int>(handler);
}
