namespace SmartData {
template <class T>
class Attribute {
public:
    void* owner;
    int unk4[3];
    unsigned char GetByte_0xC();
};
}

class CCParty {
public:
    char pad0[0xa4];
    SmartData::Attribute<bool> holdPositions;
    bool HandleMessage_ToggleHoldPartyMessage(void* message);
};

// FUNCTION: 0x0062F1F0
bool CCParty::HandleMessage_ToggleHoldPartyMessage(void* message)
{
    SmartData::Attribute<bool>* attr = &this->holdPositions;
    void** owner = (void**)attr->owner;
    unsigned char b = attr->GetByte_0xC();
    typedef void (__thiscall *SetFn)(void* self, bool hold);
    SetFn fn = (SetFn)owner[21];
    fn(attr, b == 0);
    return true;
}
