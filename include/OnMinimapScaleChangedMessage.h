#pragma once
#include "Messages/Message.h"
class OnMinimapScaleChangedMessage : public Messages::Message
{
  public:
    OnMinimapScaleChangedMessage()
    {
        unk4 = 0.0f;
    }
    virtual void *GetName();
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
    float unk4;
};
