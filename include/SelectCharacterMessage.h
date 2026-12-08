#pragma once
#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }

class SelectCharacterMessage : public Messages::GameMessage
{
  public:
    SelectCharacterMessage()
    {
        characterId = 0;
    }
    static Messages::Message *Create();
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
    unsigned int characterId; // +0x4
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
