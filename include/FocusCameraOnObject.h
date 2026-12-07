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
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    unsigned int targetObjectId;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
