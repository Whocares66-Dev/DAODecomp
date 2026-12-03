#pragma once
#include "Messages/GameMessage.h"
class DeleteSaveGameMessage : public Messages::GameMessage
{
  public:
    DeleteSaveGameMessage()
    {
        field4 = 0;
        field8 = 0;
    }
    static void *Create();
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int field4;
    int field8;
};
