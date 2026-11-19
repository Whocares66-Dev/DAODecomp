namespace std {
class wstring {
public:
    wstring(const wstring& source);
    ~wstring();
    int pad[6];
};
}

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
};
}

namespace GUI {
class GoToQuestMessage : public Messages::Message {
public:
    GoToQuestMessage(const GoToQuestMessage& other);
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual ~GoToQuestMessage() {}
    virtual void Read(void* ar);
    std::wstring text;
    int pad2[1];
    unsigned char flag;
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

// FUNCTION: 0x00609170
void GUI::GoToQuestMessage::Read(void* ar)
{
    ((Archive*)ar)->Slot5(&this->text);
    ((Archive*)ar)->Slot13(&this->flag);
}
