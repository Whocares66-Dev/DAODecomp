#pragma once
#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }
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
    static Messages::Message *Create();
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    unsigned int targetObjectId;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
