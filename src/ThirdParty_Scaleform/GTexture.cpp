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
            GTL::garray<ChangeHandler *> *handlers = new GTL::garray<ChangeHandler *>;
            pHandlerArray = reinterpret_cast<GArrayDataBase<ChangeHandler *> *>(handlers);
            if (!handlers)
                return;
            handlers->push_back(phandler);
            HandlerArrayFlag = true;
        }
        reinterpret_cast<GTL::garray<ChangeHandler *> *>(pHandlerArray)->push_back(phandler);
    }
    else
        pHandler = phandler;
}

// FUNCTION: 0x00A277B0
void GTextureImplNode::RemoveChangeHandler(ChangeHandler *phandler)
{
    if (HandlerArrayFlag)
    {
        for (UInt i = 0; i < reinterpret_cast<GTL::garray<ChangeHandler *> *>(pHandlerArray)->size(); i++)
            if ((*reinterpret_cast<GTL::garray<ChangeHandler *> *>(pHandlerArray))[i] == phandler)
            {
                reinterpret_cast<GTL::garray<ChangeHandler *> *>(pHandlerArray)->remove(i);
                if (reinterpret_cast<GTL::garray<ChangeHandler *> *>(pHandlerArray)->size() == 1)
                {
                    ChangeHandler *poldHandler = (*reinterpret_cast<GTL::garray<ChangeHandler *> *>(pHandlerArray))[0];
                    delete reinterpret_cast<GTL::garray<ChangeHandler *> *>(pHandlerArray);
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
    GTL::garray<ChangeHandler *> *p = reinterpret_cast<GTL::garray<ChangeHandler *> *>(pHandlerArray);
    if (p && HandlerArrayFlag)
    {
        delete p;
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

// Shared ICF stubs (0x0041F050, 0x00423EE0).
GTexture::Handle GTextureImplNode::GetUserData() const
{
    return UserHandle;
}

void GTextureImplNode::SetUserData(Handle data)
{
    UserHandle = data;
}
