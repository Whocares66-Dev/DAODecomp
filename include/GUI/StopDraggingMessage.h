#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }
namespace GUI
{
class StopDraggingMessage : public Messages::Message
{
  public:
    StopDraggingMessage() : Messages::Message()
    {
        cancelled = 0;
    }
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
        return new StopDraggingMessage(*this);
    }
    virtual void InitType()
    {
        if ((GetType::s_guard & 1) == 0)
        {
            GetType::s_guard = GetType::s_guard | 1;
            Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
        }
    }
    virtual ECBase::ECString *GetName()
    {
        static ECBase::ECString s_name(L"StopDraggingMessage");
        return &s_name;
    }
    virtual void Read(Messages::DataStream *stream);
    unsigned char cancelled;
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
} // namespace GUI
