#include "GTextureImplNode.h"

// FUNCTION: 0x00A278A0
GTextureImplNode::~GTextureImplNode()
{
    if (pHandlerArray && HandlerArrayFlag)
        delete pHandlerArray;
    if (pNext)
    {
        RemoveNode();
    }
}

// FUNCTION: 0x00A275F0 GTexture::~GTexture

// FUNCTION: 0x00A27620
void GTextureImplNode::CallOnChange(int event)
{
    GRenderer *renderer = GetRenderer();
    const ChangeHandler::EventType change = static_cast<ChangeHandler::EventType>(event);
    if (HandlerArrayFlag)
    {
        for (UPInt i = 0; i < pHandlerArray->size(); ++i)
            (*pHandlerArray)[i]->OnChange(renderer, change);
    }
    else if (pHandler)
    {
        pHandler->OnChange(renderer, change);
    }
}

// FUNCTION: 0x00A27680
bool GTextureImplNode::CallRecreate() const
{
    GRenderer *renderer = GetRenderer();
    if (HandlerArrayFlag)
    {
        for (UPInt i = 0; i < pHandlerArray->size(); ++i)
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
            pHandlerArray = handlers;
            if (!handlers)
                return;
            handlers->push_back(phandler);
            HandlerArrayFlag = true;
        }
        pHandlerArray->push_back(phandler);
    }
    else
        pHandler = phandler;
}

// FUNCTION: 0x00A277B0
void GTextureImplNode::RemoveChangeHandler(ChangeHandler *phandler)
{
    if (HandlerArrayFlag)
    {
        for (UInt i = 0; i < pHandlerArray->size(); i++)
            if ((*pHandlerArray)[i] == phandler)
            {
                pHandlerArray->remove(i);
                if (pHandlerArray->size() == 1)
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

// Shared ICF stubs (0x0041F050, 0x00423EE0).
GTexture::Handle GTextureImplNode::GetUserData() const
{
    return UserHandle;
}

void GTextureImplNode::SetUserData(Handle data)
{
    UserHandle = data;
}
