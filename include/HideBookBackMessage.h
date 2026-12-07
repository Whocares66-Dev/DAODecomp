#pragma once
#include "Messages/Message.h"

class HideBookBackMessage : public Messages::Message
{
  public:
    HideBookBackMessage()
    {
    }
    virtual void *GetName();
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
