#pragma once
#include "Messages/GameMessage.h"
class RawInputMessage : public Messages::GameMessage
{
  public:
    RawInputMessage()
    {
        inputWord = 0;
    }
    RawInputMessage(const RawInputMessage &other) : Messages::GameMessage(other)
    {
        inputWord = other.inputWord;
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
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    unsigned int inputWord;
};
