#pragma once
#include "Messages/Message.h"

class OpenTechnicalHelpMessage : public Messages::Message
{
  public:
    OpenTechnicalHelpMessage()
    {
    }
    static Messages::ClassInfo s_classInfo;
    static Messages::Message *Create();
    struct GetType
    {
        static unsigned int s_guard;
    };
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
};
