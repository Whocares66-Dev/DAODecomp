#pragma once
#include "Messages/GameMessage.h"
#include <new>
class SelectPreviousCharacterMessage : public Messages::GameMessage
{
  public:
    SelectPreviousCharacterMessage()
    {
    }
    SelectPreviousCharacterMessage(const SelectPreviousCharacterMessage &other) : Messages::GameMessage(other)
    {
    }
    static void *Create();
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
