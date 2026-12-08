#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }
class ScriptDialogResultMessage : public Messages::Message
{
  public:
    ScriptDialogResultMessage() : Messages::Message()
    {
        ScriptDialogResultMessage_data.dialogId = 0;
        ScriptDialogResultMessage_data.resultCode = 0;
        ScriptDialogResultMessage_data.targetObjectId = 0;
    }
    ScriptDialogResultMessage(const ScriptDialogResultMessage &other) : Messages::Message(other)
    {
        ScriptDialogResultMessage_data.dialogId = other.ScriptDialogResultMessage_data.dialogId;
        ScriptDialogResultMessage_data.resultCode = other.ScriptDialogResultMessage_data.resultCode;
        ScriptDialogResultMessage_data.targetObjectId = other.ScriptDialogResultMessage_data.targetObjectId;
    }
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    struct Data
    {
        int dialogId;
        int resultCode;
        int targetObjectId;
    };
    Data ScriptDialogResultMessage_data;
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
