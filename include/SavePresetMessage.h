#pragma once
#include "Messages/GameMessage.h"
#include <new>
class SavePresetMessage : public Messages::GameMessage
{
  public:
    SavePresetMessage() : Messages::GameMessage()
    {
        presetIndex = 0;
    }
    SavePresetMessage(const SavePresetMessage &other) : Messages::GameMessage(other)
    {
        presetIndex = other.presetIndex;
    }
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    static void *Create();
    int presetIndex;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
