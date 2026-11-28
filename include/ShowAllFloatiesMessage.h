#pragma once
#include "Messages/GameMessage.h"
#include <new>
class ShowAllFloatiesMessage : public Messages::GameMessage
{
  public:
    ShowAllFloatiesMessage()
    {
        unk4 = 0;
    }
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual void Read(void *stream);
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static int s_guard;
    };
    int unk4;
};
