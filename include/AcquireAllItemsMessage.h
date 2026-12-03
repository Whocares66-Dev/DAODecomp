#pragma once
#include "Messages/GameMessage.h"
class AcquireAllItemsMessage : public Messages::GameMessage
{
  public:
    AcquireAllItemsMessage() : Messages::GameMessage()
    {
        sourceId = 0;
    }
    AcquireAllItemsMessage(const AcquireAllItemsMessage &other) : Messages::GameMessage(other)
    {
        sourceId = other.sourceId;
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
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    unsigned int sourceId;
};
