namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static int s_instanceCount;
};
}

class ExitPartyPickerMessage : public Messages::Message {
public:
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

class GameModePartyPicker {
public:
    char pad0[0xa0];
    bool showing;
    bool leaving;
    void ApplyPartyChanges();
    bool HandleMessage_ExitPartyPickerMessage(void* msg);
    bool HandleMessage_SubmitPartyChangesMessage(void* msg);
};

// FUNCTION: 0x00767060
bool GameModePartyPicker::HandleMessage_SubmitPartyChangesMessage(void* msg)
{
    if (!showing && !leaving) {
        ApplyPartyChanges();
        ExitPartyPickerMessage msg;
        return HandleMessage_ExitPartyPickerMessage(&msg);
    }
    return true;
}
