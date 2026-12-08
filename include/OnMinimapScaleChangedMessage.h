#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }
class OnMinimapScaleChangedMessage : public Messages::Message
{
  public:
    OnMinimapScaleChangedMessage()
    {
        scale = 0.0f;
    }
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    float scale;
};
