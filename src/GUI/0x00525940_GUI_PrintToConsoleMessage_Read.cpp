#include <windows.h>

namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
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
    virtual void Slot7(void* p);
    virtual void Slot8();
    virtual void Slot9(void* p);
    virtual void Slot10();
    virtual void Slot11(void* p);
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
    static int s_instanceCount;
};
}

namespace GUI {
class GUIMessage : public Messages::Message {
public:
};

class PrintToConsoleMessage : public GUI::GUIMessage {
public:
    PrintToConsoleMessage(const std::wstring& text, int kind, float seconds);
    PrintToConsoleMessage(const PrintToConsoleMessage& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~PrintToConsoleMessage();
    virtual void Read(void* ar);
    std::wstring text;
    int unk18;
    int unk1C;
    int kind;
    float seconds;
};
}

// FUNCTION: 0x00525940
void GUI::PrintToConsoleMessage::Read(void* ar)
{
    ((Archive*)ar)->Slot5(&this->text);
    ((Archive*)ar)->Slot9(&this->kind);
    ((Archive*)ar)->Slot7(&this->seconds);
}
