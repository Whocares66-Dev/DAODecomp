namespace Messages {
class ClassInfo;
class GameMessage {
public:
    virtual void * GetName();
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
    virtual void Slot8(void* p);
    virtual void Slot9(void* p);
};

class UpdateHeroAppearanceMessage : public Messages::GameMessage {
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
    int unk4;
    int unk8;
    int unkC;
};

// FUNCTION: 0x00773550
void UpdateHeroAppearanceMessage::Read(void* stream)
{
    ((Archive*)stream)->Slot9(&this->unk4);
    ((Archive*)stream)->Slot8(&this->unk8);
    ((Archive*)stream)->Slot8(&this->unkC);
}
