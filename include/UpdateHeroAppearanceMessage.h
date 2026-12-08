#pragma once
#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }

class UpdateHeroAppearanceMessage : public Messages::GameMessage
{
  public:
    UpdateHeroAppearanceMessage() : heroIndex(0), saveIndex(0), refreshSaveList(0)
    {
    }
    static Messages::Message *Create();
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::GameMessage::StaticClassInfo())
    int heroIndex;
    unsigned int saveIndex;
    unsigned int refreshSaveList;
};
