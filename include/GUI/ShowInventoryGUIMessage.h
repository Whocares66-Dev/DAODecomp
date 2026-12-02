#pragma once
#include "Messages/Message.h"
using Messages::ClassInfo;

namespace GUI
{
class ShowInventoryGUIMessage : public Messages::Message
{
  public:
    ShowInventoryGUIMessage()
    {
        showContainer = false;
        containerId = 0;
        canAddItemsToContainer = false;
    }
    static void *Create();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *ar);
    virtual void *GetName();
    bool showContainer;
    int containerId;
    bool canAddItemsToContainer;
    static ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
} // namespace GUI
