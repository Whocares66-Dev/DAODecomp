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
    ShowContainerGUIMessage(unsigned int container, unsigned char canAddItems);
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    virtual void *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    unsigned int container;
    unsigned char canAddItems;
};
} // namespace GUI
