#pragma once
#include "Messages/Message.h"

class ScriptDialogResultMessage : public Messages::Message
{
  public:
    ScriptDialogResultMessage() : dialogId(0), resultCode(0), targetObjectId(0)
    {
    }
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    int dialogId;       // +0x04
    int resultCode;     // +0x08
    int targetObjectId; // +0x0C
    static Messages::Message *Create();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
};
