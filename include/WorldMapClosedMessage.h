#pragma once
#include "Messages/GameMessage.h"
class WorldMapClosedMessage : public Messages::GameMessage
{
  public:
    WorldMapClosedMessage() : value(0)
    {
    }
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int value;
};
