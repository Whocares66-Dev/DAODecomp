namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    int buf[4];
    unsigned int size;
    unsigned int capacity;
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
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13(void* p);
};

namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
};
}

class ShowItemExamineMessage : public Messages::Message {
public:
    ShowItemExamineMessage();
    ShowItemExamineMessage(const ShowItemExamineMessage& other);
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual ~ShowItemExamineMessage();
    virtual void Read(void* stream);
    std::wstring name;
    int unk1C;
    bool flag20;
    bool flag21;
};

// FUNCTION: 0x0071FF60
void ShowItemExamineMessage::Read(void* stream)
{
    ((Archive*)stream)->Slot5(&this->name);
    ((Archive*)stream)->Slot13(&this->flag20);
    ((Archive*)stream)->Slot13(&this->flag21);
}
