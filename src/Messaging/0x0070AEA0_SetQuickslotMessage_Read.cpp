namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

class Archive {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void* p);
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8(void* p);
};

namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
};
}

class SetQuickslotMessage : public Messages::Message {
public:
    SetQuickslotMessage();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~SetQuickslotMessage();
    virtual void Read(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();

    int unk4;
    int unk8;
    int unkC;
    std::wstring text10;
    std::wstring text2C;
};

// FUNCTION: 0x0070AEA0
void SetQuickslotMessage::Read(void* stream)
{
    Archive* s = (Archive*)stream;
    s->Slot8(&this->unk4);
    s->Slot8(&this->unk8);
    s->Slot8(&this->unkC);
    s->Slot5(&this->text10);
    s->Slot5(&this->text2C);
}
