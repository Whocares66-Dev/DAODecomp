namespace Messages {
class Message {
public:
    void* vftablePtr;
    int unk4;
    Message();
    ~Message();
};
}

class SwitchWeaponSetMessage : public Messages::Message {
public:
    static char vftable;
    SwitchWeaponSetMessage() : Messages::Message() {
        vftablePtr = &SwitchWeaponSetMessage::vftable;
        unk4 = 0;
    }
};

class CCCreature {
public:
    int pad0[0xD20 / 4];
    bool HandleMessage_SwitchWeaponSetMessage(Messages::Message* msg);
    bool HandleMessage_SwitchWeaponSetNowMessage(int unused);
};

// FUNCTION: 0x006AB3C0
bool CCCreature::HandleMessage_SwitchWeaponSetNowMessage(int unused)
{
    SwitchWeaponSetMessage msg;
    return HandleMessage_SwitchWeaponSetMessage(&msg);
}
