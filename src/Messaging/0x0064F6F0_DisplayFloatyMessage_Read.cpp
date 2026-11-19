namespace std {
class wstring {
public:
    wstring(const wstring& other);
    ~wstring();
    int pad[7];
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
};
class __declspec(novtable) GameMessage : public Message {
public:
};
}

class Stream {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void* p);
    virtual void Slot6();
    virtual void Slot7(void* p);
    virtual void Slot8(void* p);
};

class DisplayFloatyMessage : public Messages::GameMessage {
public:
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~DisplayFloatyMessage();
    virtual void Read(void* stream);
    int unk4;             // +0x04
    std::wstring text;    // +0x08
    int unk24;            // +0x24
    unsigned int colour;  // +0x28
    float duration;       // +0x2c
};

// FUNCTION: 0x0064F6F0
void DisplayFloatyMessage::Read(void* stream)
{
    Stream* s = (Stream*)stream;
    s->Slot8(&this->unk4);
    s->Slot5(&this->text);
    s->Slot8(&this->unk24);
    s->Slot8(&this->colour);
    s->Slot7(&this->duration);
}
