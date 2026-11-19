namespace Messages {
class Message {
public:
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void*stream);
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
    virtual void Slot9(void* p);
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13(void* p);
};

class SelectScreenshotMessage : public Messages::Message {
public:
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read(void*stream);
    int unk4;
    int unk8;
};

// FUNCTION: 0x006214B0
void SelectScreenshotMessage::Read(void* stream)
{
    Archive* s = (Archive*)stream;
    s->Slot9(&this->unk4);
    s->Slot13(&this->unk8);
}
