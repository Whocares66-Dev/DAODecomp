#pragma once
#include "Messages/GameMessage.h"

class PreMoveCharacterToLocationMessage : public Messages::GameMessage
{
  public:
    PreMoveCharacterToLocationMessage()
    {
    }
    PreMoveCharacterToLocationMessage(const PreMoveCharacterToLocationMessage &other) : Messages::GameMessage(other)
    {
    }
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
