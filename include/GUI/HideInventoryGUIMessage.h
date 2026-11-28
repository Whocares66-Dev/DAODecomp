#pragma once
#include "Messages/Message.h"
namespace GUI
{
class HideInventoryGUIMessage : public Messages::Message
{
  public:
    HideInventoryGUIMessage()
    {
    }
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream)
    {
    }
    virtual void *GetName();
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
} // namespace GUI
