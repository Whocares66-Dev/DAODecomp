#pragma once
#include "Messages/GameMessage.h"
class GiftItemMessage : public Messages::GameMessage
{
  public:
    GiftItemMessage() : Messages::GameMessage(), recipientId(0), itemId(0)
    {
    }
    GiftItemMessage(const GiftItemMessage &other)
        : Messages::GameMessage(other), recipientId(other.recipientId), itemId(other.itemId)
    {
    }
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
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
    int recipientId;
    int itemId;
};
