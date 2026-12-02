#pragma once
#include "Messages/GameMessage.h"
class LoadPresetMessage : public Messages::GameMessage
{
  public:
    LoadPresetMessage() : Messages::GameMessage()
    {
        presetIndex = 0;
        presetType = 0;
    }
    LoadPresetMessage(const LoadPresetMessage &other) : Messages::GameMessage(other)
    {
        presetIndex = other.presetIndex;
        presetType = other.presetType;
    }
    static void *Create();
    virtual void Read(void *ar);
    virtual void *GetName();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int presetIndex;
    int presetType;
};
