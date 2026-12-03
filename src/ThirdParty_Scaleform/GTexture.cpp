#include "gfx/GRenderer.h"
#include "gfx/GTLTypes.h"
#include "GTextureImplNode.h"

// FUNCTION: 0x00A275F0 GTexture::~GTexture
#pragma inline_depth(0)
void EmitGTextureDestructor(GTexture *texture)
{
    texture->GTexture::~GTexture();
}
#pragma inline_depth()

// FUNCTION: 0x00A27620
void GTextureImplNode::CallOnChange(int event)
{
    GRenderer *renderer = GetRenderer();
    const ChangeHandler::EventType change = static_cast<ChangeHandler::EventType>(event);
    if (HandlerArrayFlag)
    {
        for (UPInt i = 0; i < pHandlerArray->Size; ++i)
            (*pHandlerArray)[i]->OnChange(renderer, change);
    }
    else if (pHandler)
    {
        pHandler->OnChange(renderer, change);
    }
}

// FUNCTION: 0x00A27680
bool GTextureImplNode::CallRecreate()
{
    GRenderer *renderer = GetRenderer();
    if (HandlerArrayFlag)
    {
        for (UPInt i = 0; i < pHandlerArray->Size; ++i)
            if ((*pHandlerArray)[i]->Recreate(renderer))
                return true;
    }
    else if (pHandler && pHandler->Recreate(renderer))
    {
        return true;
    }
    return false;
}

// FUNCTION: 0x00A276F0
GTextureImplNode::GTextureImplNode(GRendererNode *plistRoot) : GRendererNode(plistRoot)
{
    UserHandle = 0;
    HandlerArrayFlag = 0;
    pHandler = 0;
}

// The first handler is stored directly; the second turns the storage into an
// array (the exe pushes the new handler twice there).
// FUNCTION: 0x00A27730
void GTextureImplNode::AddChangeHandler(ChangeHandler *phandler)
{
    if (pHandler)
    {
        if (!HandlerArrayFlag)
        {
            GArrayDataBase<ChangeHandler *> *handlers = new GArrayDataBase<ChangeHandler *>;
            pHandlerArray = handlers;
            if (!handlers)
                return;
            handlers->PushBack(phandler);
            HandlerArrayFlag = true;
        }
        pHandlerArray->PushBack(phandler);
    }
    else
        pHandler = phandler;
}

// FUNCTION: 0x00A277B0
void GTextureImplNode::RemoveChangeHandler(ChangeHandler *phandler)
{
    if (HandlerArrayFlag)
    {
        for (UInt i = 0; i < pHandlerArray->Size; i++)
            if ((*pHandlerArray)[i] == phandler)
            {
                pHandlerArray->RemoveAt(i);
                if (pHandlerArray->Size == 1)
                {
                    ChangeHandler *poldHandler = (*pHandlerArray)[0];
                    delete pHandlerArray;
                    pHandler = poldHandler;
                    HandlerArrayFlag = 0;
                }
            }
    }
    else if (pHandler == phandler)
    {
        pHandler = 0;
    }
}

// FUNCTION: 0x00A278A0
GTextureImplNode::~GTextureImplNode()
{
    GArrayDataBase<ChangeHandler *> *p = pHandlerArray;
    if (p && HandlerArrayFlag)
    {
        p->Clear();
        GMemory::Free(p);
    }
    if (pNext)
    {
        GRendererNode *prev = reinterpret_cast<GRendererNode *volatile &>(pPrev);
        prev->pNext = (GRendererNode *volatile &)pNext;
        pNext->pPrev = pPrev;
        pPrev = 0;
        pNext = 0;
    }
}
