#pragma once
#include "Messages/Message.h"

class OpenTechnicalHelpMessage : public Messages::Message
{
  public:
    OpenTechnicalHelpMessage()
    {
    }
    static Messages::ClassInfo s_classInfo;
    static void *Create();
    struct GetType
    {
        static unsigned int s_guard;
    };
    virtual void *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual void *Clone();
    virtual void InitType();
};
