#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }
class HideAlertMessage : public Messages::Message
{
  public:
    HideAlertMessage() : alertType(0)
    {
    }
    HideAlertMessage(const HideAlertMessage &other) : Messages::Message(other)
    {
        alertType = other.alertType;
    }
    static void *Create();
    virtual void *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int alertType;
};
