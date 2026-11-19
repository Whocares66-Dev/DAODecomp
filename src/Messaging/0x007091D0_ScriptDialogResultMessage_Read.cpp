// Candidate for 0x007091D0 ScriptDialogResultMessage::Read.

class Archive {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9(void* p);
};

namespace Messages {
class Message {
public:
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class ScriptDialogResultMessage : public Messages::Message {
public:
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
};

// FUNCTION: 0x007091D0
void ScriptDialogResultMessage::Read(void* stream)
{
    ((Archive*)stream)->Slot9(&this->ScriptDialogResultMessage_data.field0);
    ((Archive*)stream)->Slot9(&this->ScriptDialogResultMessage_data.field4);
    ((Archive*)stream)->Slot9(&this->ScriptDialogResultMessage_data.field8);
}
