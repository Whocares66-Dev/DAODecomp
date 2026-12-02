#pragma once
#include "Messages/GameMessage.h"
class FocusCameraOnObject : public Messages::GameMessage
{
  public:
    FocusCameraOnObject() : targetObjectId(0)
    {
    }
    FocusCameraOnObject(const FocusCameraOnObject &other) : Messages::GameMessage(other)
    {
        targetObjectId = other.targetObjectId;
    }
    static void *Create();
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    unsigned int targetObjectId;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
