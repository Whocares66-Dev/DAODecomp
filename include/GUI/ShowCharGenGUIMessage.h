#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }

namespace GUI
{
class ShowCharGenGUIMessage : public Messages::Message
{
  public:
    virtual Messages::ClassInfo *GetType() const
    {
        return StaticClassInfo();
    } // override slot 0, matched, 0x00608A90
    virtual Messages::Message *Clone()
    {
        return new ShowCharGenGUIMessage(*this);
    } // override slot 1, matched, 0x00608AC0
    virtual void InitType()
    {
        StaticClassInfo();
    } // override slot 2, matched, 0x00608B30
    virtual ECBase::ECString *GetName()
    {
        static ECBase::ECString s_name(L"ShowCharGenGUIMessage");
        return &s_name;
    } // new slot 6, matched, 0x00608B50
    ShowCharGenGUIMessage() : mode(0)
    {
    }
    virtual void Read(Messages::DataStream *stream);
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    static Messages::Message *Create();
    int mode; // +0x4
};
} // namespace GUI
