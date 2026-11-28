#pragma once
#include "Messages/GameMessage.h"

class SelectCharacterMessage : public Messages::GameMessage
{
  public:
    SelectCharacterMessage()
    {
        characterId = 0;
    }
    SelectCharacterMessage(const SelectCharacterMessage &other) : Messages::GameMessage(other)
    {
        characterId = other.characterId;
    }
    static void *Create();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    unsigned int characterId; // +0x4
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
