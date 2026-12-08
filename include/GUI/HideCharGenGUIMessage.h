#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }

namespace GUI
{
class HideCharGenGUIMessage : public Messages::Message
{
  public:
    HideCharGenGUIMessage() : Messages::Message()
    {
    }
    virtual Messages::ClassInfo *GetType() const
    {
        return StaticClassInfo();
    }
    virtual Messages::Message *Clone()
    {
        return new HideCharGenGUIMessage(*this);
    }
    virtual void InitType()
    {
        StaticClassInfo();
    }
    virtual ECBase::ECString *GetName()
    {
        static ECBase::ECString s_name(L"HideCharGenGUIMessage");
        return &s_name;
    }
    static HideCharGenGUIMessage *Create();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
};
} // namespace GUI
