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
    virtual void Slot8(void* p);
    virtual void Slot9(void* p);
};

class FindAbilityChainsMessage : public Messages::GameMessage {
public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual void vf10();
    virtual void Read(void* stream);
    virtual void* GetName();
    int FindAbilityChainsMessage_data;
    int unk8;
    int unkC;
};

// FUNCTION: 0x00717CA0
void FindAbilityChainsMessage::Read(void* stream)
{
    Archive* ar = (Archive*)stream;
    ar->Slot8(&this->FindAbilityChainsMessage_data);
    ar->Slot9(&this->unk8);
    ar->Slot8(&this->unkC);
}
