namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[6];
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual int GetType();
    virtual Message* Clone();
    virtual void InitType();
    virtual ~Message();
    virtual void Read(void* ar);
};
}

namespace GUI {
class GUIMessage : public Messages::Message {
public:
};

class RunConsoleCommandMessage : public GUI::GUIMessage {
public:
    RunConsoleCommandMessage();
    virtual int GetType();
    virtual Messages::Message* Clone();
    virtual void InitType();
    virtual ~RunConsoleCommandMessage();
    virtual void Read(void* ar);
    std::wstring text;
    int unk1C;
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
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Serialize(void* p);
};

// FUNCTION: 0x00525BD0
void GUI::RunConsoleCommandMessage::Read(void* ar)
{
    ((Archive*)ar)->Serialize(&this->text);
}
