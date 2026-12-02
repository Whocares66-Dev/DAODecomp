#pragma once
#include "Messages/GameMessage.h"
class UnequipItemMessage : public Messages::GameMessage
{
  public:
    UnequipItemMessage() : itemId(0)
    {
    }
    static void *Create();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~UnequipItemMessage()
    {
    }
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    unsigned int itemId;
};
