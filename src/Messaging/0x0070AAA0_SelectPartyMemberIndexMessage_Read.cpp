namespace Messages {
class GameMessage {
public:
};
}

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
    virtual void Slot9();
    virtual void Serialize(void* p);
    virtual void Slot11();
    virtual void Slot12();
    virtual void Serialize2(void* p);
};

class SelectPartyMemberIndexMessage : public Messages::GameMessage {
public:
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read(void* stream);
    unsigned short unk4;
    unsigned short unk6;
};

// FUNCTION: 0x0070AAA0
void SelectPartyMemberIndexMessage::Read(void* stream)
{
    ((Archive*)stream)->Serialize(&this->unk4);
    ((Archive*)stream)->Serialize2(&this->unk6);
}
