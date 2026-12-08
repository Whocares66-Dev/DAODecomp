#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }
namespace GUI
{
class GoToLevelUpMessage : public Messages::Message
{
  public:
    GoToLevelUpMessage() : Messages::Message()
    {
        creatureId = 0;
        preferControlledCreature = false;
    }
    virtual Messages::ClassInfo *GetType() const
    {
        return StaticClassInfo();
    }
    virtual Messages::Message *Clone()
    {
        return new GoToLevelUpMessage(*this);
    }
    virtual void InitType()
    {
        StaticClassInfo();
    }
    virtual ECBase::ECString *GetName()
    {
        static ECBase::ECString s_name(L"GoToLevelUpMessage");
        return &s_name;
    }
    virtual void Read(Messages::DataStream *ar);
    static Messages::Message *Create();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    unsigned int creatureId;
    bool preferControlledCreature;
};
} // namespace GUI
