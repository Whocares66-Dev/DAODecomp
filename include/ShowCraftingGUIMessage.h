#pragma once
#include "Messages/GameMessage.h"
namespace Messages
{
struct ClassInfo;
}
class ShowCraftingGUIMessage : public Messages::GameMessage
{
  public:
    ShowCraftingGUIMessage() : Messages::GameMessage()
    {
        craftingSkillId = 0;
    }

    explicit ShowCraftingGUIMessage(int skillId) : Messages::GameMessage(), craftingSkillId(skillId)
    {
    }
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::GameMessage::StaticClassInfo())
    unsigned int craftingSkillId;
    static Messages::Message *Create();
};
