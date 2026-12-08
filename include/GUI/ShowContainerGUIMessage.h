#pragma once
#include "Messages/Message.h"
namespace GUI
{
class ShowContainerGUIMessage : public Messages::Message
{
  public:
    ShowContainerGUIMessage() : Messages::Message()
    {
        container = 0;
        canAddItems = 0;
    }
    ShowContainerGUIMessage(unsigned int container, bool canAddItems);
    static Messages::Message *Create();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    unsigned int container;
    bool canAddItems;
};
} // namespace GUI
