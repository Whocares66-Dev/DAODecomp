#pragma once
#include "Messages/GameMessage.h"
class ShowFloatyMessage : public Messages::GameMessage
{
  public:
    ShowFloatyMessage() : Messages::GameMessage()
    {
        unk4 = 0;
    }
    ShowFloatyMessage(const ShowFloatyMessage &other) : Messages::GameMessage(other)
    {
        unk4 = other.unk4;
    }
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    static Messages::GameMessage *Create();
    int unk4;
};
