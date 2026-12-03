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
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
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
