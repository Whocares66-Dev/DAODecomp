#pragma once
namespace Messages {
struct ClassInfo { void* name; ClassInfo* parent; };
class Message {
public:
    Message();
    Message(const Message& other);
    static ClassInfo s_classInfo;
    virtual void* GetType();
    virtual void* Clone() = 0;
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
    ScriptDialogResultMessage(const ScriptDialogResultMessage& other) : Messages::Message(other) {
        ScriptDialogResultMessage_data.field0 = other.ScriptDialogResultMessage_data.field0;
        ScriptDialogResultMessage_data.field4 = other.ScriptDialogResultMessage_data.field4;
        ScriptDialogResultMessage_data.field8 = other.ScriptDialogResultMessage_data.field8;
    }
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read(void* stream);
    struct Data { int field0; int field4; int field8; };
    Data ScriptDialogResultMessage_data;
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
