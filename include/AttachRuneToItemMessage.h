#pragma once
#include "Messages/GameMessage.h"
class AttachRuneToItemMessage : public Messages::GameMessage
{
  public:
    AttachRuneToItemMessage() : runeItemId(0), slotIndex(0)
    {
    }
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    static void *Create();
    unsigned int runeItemId;
    unsigned int slotIndex;
    struct GetType
    {
        static unsigned int s_guard;
    };
    static Messages::ClassInfo s_classInfo;
};
