void* operator_new(unsigned int size);

class CCParty {
public:
    CCParty(int playerId, unsigned int arg);
    void RegisterWithTokenManager();
    int EnsurePlotManager();
    char pad0[0x4b0];
};

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class Lookup, class Storage, class Notification> class Attribute {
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
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void SetValue(T value);
    int pad4[3];
};
}

class CCPlayer {
public:
    char pad0[0x58];
    CCParty* party;
    int unk5C;
    int playerId;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrFloat64;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrBool74;
    __forceinline int GetPlayerId() const { return playerId; }
    CCParty* CreateParty(unsigned int arg);
};

// FUNCTION: 0x0069D200
CCParty* CCPlayer::CreateParty(unsigned int arg)
{
    CCParty* p = new CCParty(GetPlayerId(), arg);
    party = p;
    party->RegisterWithTokenManager();
    party->EnsurePlotManager();
    attrFloat64.SetValue(1.0f);
    attrBool74.SetValue(false);
    return party;
}
