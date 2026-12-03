#pragma once
#include "Messages/GameMessage.h"
class InventoryClosedMessage : public Messages::GameMessage
{
  public:
    InventoryClosedMessage()
    {
    }
    InventoryClosedMessage(const InventoryClosedMessage &other) : Messages::GameMessage(other)
    {
    }
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    static Messages::ClassInfo s_classInfo;
    static Messages::Message *Create();
    struct GetType
    {
        static unsigned int s_guard;
    };
};
