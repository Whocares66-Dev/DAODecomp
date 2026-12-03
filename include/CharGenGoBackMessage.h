#pragma once
#include "Messages/GameMessage.h"
class CharGenGoBackMessage : public Messages::GameMessage
{
  public:
    CharGenGoBackMessage() : Messages::GameMessage()
    {
    }
    CharGenGoBackMessage(const CharGenGoBackMessage &other) : Messages::GameMessage(other)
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
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
