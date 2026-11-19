// Candidate for 0x00709080 ScriptDialogResultMessage::Create.

namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
};
}

class ScriptDialogResultMessage : public Messages::Message {
public:
    ScriptDialogResultMessage() : Messages::Message() {
        ScriptDialogResultMessage_data.field0 = 0;
        ScriptDialogResultMessage_data.field4 = 0;
        ScriptDialogResultMessage_data.field8 = 0;
    }
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read(void* stream);
    struct Data {
        int field0;
        int field4;
        int field8;
    };
    Data ScriptDialogResultMessage_data;
    static void* Create();
};

// FUNCTION: 0x00709080
void* ScriptDialogResultMessage::Create()
{
    return new ScriptDialogResultMessage();
}
