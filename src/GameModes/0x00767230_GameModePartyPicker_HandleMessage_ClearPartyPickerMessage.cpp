namespace Messages {
class Message {
public:
    Message();
    virtual void GetType();
    virtual void Clone();
    virtual void InitType();
    virtual ~Message();
};
}

class UnselectPartyMemberMessage : public Messages::Message {
public:
    virtual void GetType() {}
    virtual void Clone() {}
    virtual void InitType() {}
};

class GameModePartyPicker {
public:
    bool HandleMessage_UnselectPartyMemberMessage(Messages::Message* msg);
    bool HandleMessage_ClearPartyPickerMessage(void* msg);
};

struct PickerLocals {
    UnselectPartyMemberMessage m;
    volatile unsigned char tmp;
};

// FUNCTION: 0x00767230
bool GameModePartyPicker::HandleMessage_ClearPartyPickerMessage(void* msg)
{
    unsigned char i = 0;
    do {
        {
            PickerLocals p;
            p.tmp = i;
            HandleMessage_UnselectPartyMemberMessage(&p.m);
        }
        i = i + 1;
    } while (i < 4);
    return true;
}
