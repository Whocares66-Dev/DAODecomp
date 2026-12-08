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
        if ((GetType::s_guard & 1) == 0)
        {
            GetType::s_guard = GetType::s_guard | 1;
            Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
        }
        return &s_classInfo;
    } // override slot 0, matched, 0x00608A90
    virtual Messages::Message *Clone()
    {
        return new ShowCharGenGUIMessage(*this);
    } // override slot 1, matched, 0x00608AC0
    virtual void InitType()
    {
        if ((GetType::s_guard & 1) == 0)
        {
            GetType::s_guard = GetType::s_guard | 1;
            Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
        }
    } // override slot 2, matched, 0x00608B30
    virtual ECBase::ECString *GetName()
    {
        static unsigned int s_guard;
        static ECBase::ECString s_name(L"ShowCharGenGUIMessage");
        return &s_name;
    } // new slot 6, matched, 0x00608B50
    ShowCharGenGUIMessage() : mode(0)
    {
    }
    virtual void Read(Messages::DataStream *stream);
    struct GetType
    {
        static unsigned int s_guard;
    };
    static Messages::ClassInfo s_classInfo;
    static Messages::Message *Create();
    int mode; // +0x4
};
} // namespace GUI
