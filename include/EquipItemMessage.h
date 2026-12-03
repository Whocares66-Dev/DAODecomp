#pragma once
#include "Messages/GameMessage.h"

class EquipItemMessage : public Messages::GameMessage
{
  public:
    EquipItemMessage() : Messages::GameMessage()
    {
        itemId = 0;
        equipSlot = 0;
    }
    EquipItemMessage(const EquipItemMessage &other) : Messages::GameMessage(other)
    {
        itemId = other.itemId;
        equipSlot = other.equipSlot;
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
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    unsigned int itemId;
    int equipSlot;
};
