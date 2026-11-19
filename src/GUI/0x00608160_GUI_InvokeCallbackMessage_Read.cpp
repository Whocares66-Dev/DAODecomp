#include <windows.h>

namespace std {
struct wstring {
    int pad[5];
    wstring(const wchar_t* s);
    ~wstring();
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
};

namespace Messages {
class Message {
public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* ar);
};
class GameMessage : public Message {
public:
};
}

namespace GUI {
class InvokeCallbackMessage : public Messages::GameMessage {
public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~InvokeCallbackMessage();
    virtual void Read(void* ar);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    std::wstring name4;
    int pad18[2];
    std::wstring name20;
    int pad34[2];
    std::wstring name3C;
    int pad50[2];
};
}

// FUNCTION: 0x00608160
void GUI::InvokeCallbackMessage::Read(void* ar)
{
    ((Archive*)ar)->Slot5(&this->name4);
    ((Archive*)ar)->Slot5(&this->name20);
    ((Archive*)ar)->Slot5(&this->name3C);
}
