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
    struct GetType
    {
        static int s_guard;
    };
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::ClassInfo s_classInfo;
    int heroIndex;
    unsigned int saveIndex;
    unsigned int refreshSaveList;
};
