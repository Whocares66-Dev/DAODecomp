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
    static void *Create();
    virtual Messages::ClassInfo *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual void Read(Messages::DataStream *stream);
    virtual void *GetName();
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
