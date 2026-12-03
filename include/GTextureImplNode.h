#pragma once
// GTextureImplNode: the renderer's texture, on the renderer's list of nodes
// (GRendererNode at +8); 0x1C bytes.
#include "gfx/GRenderer.h"
#include "GRendererNode.h"
#include "gfx/GArray.h"

class GTextureImplNode : public GTexture, public GRendererNode
{
  public:
    GTextureImplNode(GRendererNode *list); // 0x00A276F0
    virtual ~GTextureImplNode();           // 0x00A278A0 (deleting 0x00A27930)

    virtual Handle GetUserData() const;                       // 0x0041F050
    virtual void SetUserData(Handle data);                    // 0x00423EE0
    virtual void AddChangeHandler(ChangeHandler *handler);    // 0x00A27730
    virtual void RemoveChangeHandler(ChangeHandler *handler); // 0x00A277B0

    void CallOnChange(int event); // 0x00A27620
    bool CallRecreate();          // 0x00A27680

    Handle UserHandle;     // +0x10 (GetUserData/SetUserData)
    bool HandlerArrayFlag; // +0x14: the handlers are in pHandlerArray
    union                  // +0x18
    {
        ChangeHandler *pHandler;
        GArrayDataBase<ChangeHandler *> *pHandlerArray;
    };
};
