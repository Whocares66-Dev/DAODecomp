#pragma once
#include "Messages/GameMessage.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }
class SetQuickslotMessage : public Messages::GameMessage
{
  public:
    SetQuickslotMessage();
    SetQuickslotMessage(const SetQuickslotMessage &);
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~SetQuickslotMessage();
    virtual void Read(Messages::DataStream *);
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    static Messages::Message *Create();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::GameMessage::StaticClassInfo())
    unsigned int creatureId;
    unsigned int slotIndex;
    unsigned int abilityId;
    ECBase::ECString itemTag;
    ECBase::ECString itemTemplateResRef;
};
