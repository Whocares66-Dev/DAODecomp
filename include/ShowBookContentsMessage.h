#pragma once
#include "Messages/Message.h"

class ShowBookContentsMessage : public Messages::Message
{
  public:
    ShowBookContentsMessage()
    {
    }
    virtual void *GetName();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
