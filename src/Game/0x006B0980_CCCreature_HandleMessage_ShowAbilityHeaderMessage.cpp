namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class A, class B, class C>
class Attribute {
public:
    Attribute(void* value);
    ~Attribute();
    int pad[4];
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

class MinimizedAbilityHeaderList {
public:
    void Remove(const void* value);
};

class AbilityMessage {
public:
    int header;             // 0x00
    char payload[2];        // 0x04
    unsigned char kind;     // 0x06
};

class CCCreature {
public:
    int pad0[0x70C / 4];
    int minimizedSkillHeaders[7];    // 0x70C
    int minimizedTalentHeaders[7];   // 0x728
    bool HandleMessage_ShowAbilityHeaderMessage(AbilityMessage* msg);
};

// FUNCTION: 0x006B0980
bool CCCreature::HandleMessage_ShowAbilityHeaderMessage(AbilityMessage* msg)
{
    if (msg->kind == 3)
    {
        SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr(&msg->payload);
        ((MinimizedAbilityHeaderList*)((Stub*)minimizedSkillHeaders)->GetAddress_0xC())->Remove(&attr);
    }
    else
    {
        SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr(&msg->payload);
        ((MinimizedAbilityHeaderList*)((Stub*)minimizedTalentHeaders)->GetAddress_0xC())->Remove(&attr);
    }
    return true;
}
