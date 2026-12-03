#pragma once
#include "Messages/GameMessage.h"
class ShowCraftingGUIMessage : public Messages::GameMessage
{
  public:
    ShowCraftingGUIMessage() : Messages::GameMessage()
    {
        craftingSkillId = 0;
    }
    ShowCraftingGUIMessage(const ShowCraftingGUIMessage &other) : Messages::GameMessage(other)
    {
        craftingSkillId = other.craftingSkillId;
    }
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    unsigned int craftingSkillId;
    static void *Create();
};
