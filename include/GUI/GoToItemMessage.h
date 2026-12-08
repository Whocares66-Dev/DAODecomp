#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"
#include <windows.h>
namespace Messages { struct ClassInfo; }
namespace GUI
{
class GoToItemMessage : public Messages::Message
{
  public:
    GoToItemMessage() : Messages::Message()
    {
        itemId = 0;
    }
    virtual Messages::ClassInfo *GetType() const
    {
        return StaticClassInfo();
    }
    virtual Messages::Message *Clone()
    {
        GoToItemMessage *result = 0;
        result = new GoToItemMessage(*this);
        return result;
    }
    virtual void InitType()
    {
        StaticClassInfo();
    }
    virtual ECBase::ECString *GetName()
    {
        static ECBase::ECString s_name(L"GoToItemMessage");
        return &s_name;
    }
    virtual void Read(Messages::DataStream *stream);
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    unsigned int itemId;
    static Messages::Message *Create();
};
} // namespace GUI
