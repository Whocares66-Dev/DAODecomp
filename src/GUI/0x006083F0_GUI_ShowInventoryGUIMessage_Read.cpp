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
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13(void* p);
};

namespace Messages {
class Message {
public:
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

namespace GUI {
class ShowInventoryGUIMessage : public Messages::Message {
public:
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    void Read(void* ar);
    int unk4;
    int unk8;
    int unkC;
};
}

// FUNCTION: 0x006083F0
void GUI::ShowInventoryGUIMessage::Read(void* ar)
{
    ((Archive*)ar)->Slot13(&this->unk4);
    ((Archive*)ar)->Slot8(&this->unk8);
    ((Archive*)ar)->Slot13(&this->unkC);
}
