#pragma once
#include "Messages/GameMessage.h"
class CenterOnObjectMessage : public Messages::GameMessage
{
  public:
    CenterOnObjectMessage() : Messages::GameMessage()
    {
        objectId = 0;
    }
    CenterOnObjectMessage(const CenterOnObjectMessage &other) : Messages::GameMessage(other)
    {
        objectId = other.objectId;
    }
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void vf0C();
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
    unsigned int objectId;
};
