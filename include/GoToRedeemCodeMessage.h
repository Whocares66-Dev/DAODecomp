#pragma once
#include "Messages/Message.h"

class GoToRedeemCodeMessage : public Messages::Message
{
  public:
    GoToRedeemCodeMessage()
    {
    }
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void *GetName();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
