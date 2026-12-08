#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"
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
    ShowInventoryGUIMessage(int container, bool canAdd)
    {
        showContainer = true;
        containerId = container;
        canAddItemsToContainer = canAdd;
    }
    static Messages::Message *Create();
    virtual Messages::ClassInfo *GetType() const
    {
        if ((GetType::s_guard & 1) == 0)
        {
            GetType::s_guard = GetType::s_guard | 1;
            Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
        }
        return &s_classInfo;
    }
    virtual Messages::Message *Clone()
    {
        return new GUI::ShowInventoryGUIMessage(*this);
    }
    virtual void InitType()
    {
        if ((GetType::s_guard & 1) == 0)
        {
            GetType::s_guard = GetType::s_guard | 1;
            Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
        }
    }
    virtual void Read(Messages::DataStream *ar);
    virtual ECBase::ECString *GetName()
    {
        static ECBase::ECString s_name(L"ShowInventoryGUIMessage");
        return &s_name;
    }
    bool showContainer;
    unsigned int containerId;
    bool canAddItemsToContainer;
    static ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
} // namespace GUI
