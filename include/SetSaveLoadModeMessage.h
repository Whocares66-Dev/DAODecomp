#pragma once
#include "Messages/GameMessage.h"
#include <new>

class SetSaveLoadModeMessage : public Messages::GameMessage
{
  public:
    SetSaveLoadModeMessage() : Messages::GameMessage()
    {
        saveLoadMode = 0;
    }
    SetSaveLoadModeMessage(const SetSaveLoadModeMessage &other) : Messages::GameMessage(other)
    {
        saveLoadMode = other.saveLoadMode;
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
    int saveLoadMode;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
