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
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    static Messages::ClassInfo s_classInfo;
    static void *Create();
    struct GetType
    {
        static unsigned int s_guard;
    };
};
