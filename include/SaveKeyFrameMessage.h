#pragma once
#include "Messages/GameMessage.h"

class SaveKeyFrameMessage : public Messages::GameMessage
{
  public:
    SaveKeyFrameMessage()
    {
    }
    SaveKeyFrameMessage(const SaveKeyFrameMessage &other) : Messages::GameMessage(other)
    {
    }
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    static SaveKeyFrameMessage *Create();
    struct GetType
    {
        static unsigned int s_guard;
    };
};
