#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }
namespace GUI
{
class TestSoundSetMessage : public Messages::Message
{
  public:
    TestSoundSetMessage()
    {
        soundSetId = 0;
    }
    virtual Messages::ClassInfo *GetType() const
    {
        return StaticClassInfo();
    }
    virtual Messages::Message *Clone()
    {
        return new TestSoundSetMessage(*this);
    }
    virtual void InitType()
    {
        StaticClassInfo();
    }
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName()
    {
        static ECBase::ECString s_name(L"TestSoundSetMessage");
        return &s_name;
    }
    static Messages::Message *Create();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    unsigned int soundSetId;
};
} // namespace GUI
