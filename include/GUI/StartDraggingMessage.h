#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }
namespace GUI
{
class StartDraggingMessage : public Messages::Message
{
  public:
    StartDraggingMessage() : Messages::Message(), x(0.0f), y(0.0f)
    {
    }
    virtual Messages::ClassInfo *GetType() const
    {
        static unsigned int s_guard;
        if ((s_guard & 1) == 0)
        {
            s_guard = s_guard | 1;
            Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
        }
        return &s_classInfo;
    }
    virtual Messages::Message *Clone()
    {
        return new StartDraggingMessage(*this);
    }
    virtual void InitType()
    {
        StartDraggingMessage::GetType();
    }
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName()
    {
        static ECBase::ECString s_name(L"StartDraggingMessage");
        return &s_name;
    }
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    float x;
    float y;
};
} // namespace GUI
