#pragma once
#include "Messages/Message.h"

class OpenTechnicalHelpMessage : public Messages::Message
{
  public:
    OpenTechnicalHelpMessage()
    {
    }
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    static Messages::Message *Create();
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
};
