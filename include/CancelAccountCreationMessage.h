#pragma once
#include "Messages/Message.h"

class CancelAccountCreationMessage : public Messages::Message
{
  public:
    CancelAccountCreationMessage()
    {
    }
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream)
    {
    }
    virtual void *GetName();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
