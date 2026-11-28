#pragma once
#include "Messages/GameMessage.h"
class ShowCraftingGUIMessage : public Messages::GameMessage
{
  public:
    ShowCraftingGUIMessage() : Messages::GameMessage()
    {
        unk4 = 0;
    }
    ShowCraftingGUIMessage(const ShowCraftingGUIMessage &other) : Messages::GameMessage(other)
    {
        unk4 = other.unk4;
    }
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~ShowCraftingGUIMessage()
    {
    }
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int unk4;
    static void *Create();
};
