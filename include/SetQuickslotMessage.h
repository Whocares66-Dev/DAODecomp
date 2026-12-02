#pragma once
#include "Messages/GameMessage.h"
#include "ECBase/ECString.h"
class SetQuickslotMessage : public Messages::GameMessage
{
  public:
    SetQuickslotMessage();
    SetQuickslotMessage(const SetQuickslotMessage &);
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~SetQuickslotMessage();
    virtual void Read(void *);
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    unsigned int creatureId;
    unsigned int slotIndex;
    int abilityId;
    ECBase::ECString itemTag;
    ECBase::ECString itemTemplateResRef;
};
