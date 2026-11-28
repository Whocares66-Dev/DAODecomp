#pragma once
#include "Messages/GameMessage.h"
class HideCraftingGUIMessage : public Messages::GameMessage
{
  public:
    HideCraftingGUIMessage() : Messages::GameMessage()
    {
    }
    HideCraftingGUIMessage(const HideCraftingGUIMessage &other) : Messages::GameMessage(other)
    {
    }
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void *GetName();
    virtual void vf1C();
    virtual void GetClearColor();
    virtual void vf24();
    virtual void vf28();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
