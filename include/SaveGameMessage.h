#pragma once
#include "Messages/GameMessage.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }
class SaveGameMessage : public Messages::GameMessage
{
  public:
    SaveGameMessage();
    SaveGameMessage(const SaveGameMessage &);
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *);
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int slot; // save slot (-1 = next auto/default slot)
    int kind; // save kind (ManualSave=0, AutoSave=1, QuickSave=2, PostCampaignSave=3)
    ECBase::ECString name;
};
