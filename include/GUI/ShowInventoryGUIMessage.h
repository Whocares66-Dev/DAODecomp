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
        return StaticClassInfo();
    }
    virtual Messages::Message *Clone()
    {
        return new GUI::ShowInventoryGUIMessage(*this);
    }
    virtual void InitType()
    {
        StaticClassInfo();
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
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
};
} // namespace GUI
