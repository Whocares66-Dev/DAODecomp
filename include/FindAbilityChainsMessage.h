#pragma once
#include "Messages/GameMessage.h"
class FindAbilityChainsMessage : public Messages::GameMessage
{
  public:
    FindAbilityChainsMessage()
    {
        FindAbilityChainsMessage_data = 0;
        unk8 = 0;
        unkC = 0;
    }
    static void *Create();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C();
    virtual void GetClearColor();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    int FindAbilityChainsMessage_data;
    int unk8;
    int unkC;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
