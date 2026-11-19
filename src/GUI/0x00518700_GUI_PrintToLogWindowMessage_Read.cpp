namespace std {
class wstring {
public:
    wstring(const wstring& other);
    ~wstring();
    int data[7];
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
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
};
}

namespace GUI {
class GUIMessage : public Messages::Message {
public:
};

class PrintToLogWindowMessage : public GUI::GUIMessage {
public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual ~PrintToLogWindowMessage();
    virtual void Read(void* archive);
    std::wstring text4;
    std::wstring text20;
    bool unk3C;
};
}

// FUNCTION: 0x00518700
void GUI::PrintToLogWindowMessage::Read(void* archive)
{
    ((Archive*)archive)->Slot5(&this->text4);
    ((Archive*)archive)->Slot5(&this->text20);
    ((Archive*)archive)->Slot13(&this->unk3C);
}
