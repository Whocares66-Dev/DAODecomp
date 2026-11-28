#pragma once
#include "Messages/GameMessage.h"
class SelectNextCharacterMessage : public Messages::GameMessage
{
  public:
    SelectNextCharacterMessage()
    {
    }
    SelectNextCharacterMessage(const SelectNextCharacterMessage &other) : Messages::GameMessage(other)
    {
    }
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    static void *Create();
    struct GetType
    {
        static unsigned int s_guard;
    };
};
