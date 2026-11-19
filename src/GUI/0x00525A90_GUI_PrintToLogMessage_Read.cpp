#include <windows.h>

namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& other);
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
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11(void* p);
};

namespace Messages {
class Message {
public:
    Message();
    virtual void GetType();
    virtual void Clone();
    virtual void InitType();
    virtual ~Message();
    virtual void Read(void* ar);
};
}

namespace GUI {
class GUIMessage : public Messages::Message {
public:
};

class PrintToLogMessage : public GUI::GUIMessage {
public:
    virtual void GetType();
    virtual void Clone();
    virtual void InitType();
    virtual ~PrintToLogMessage();
    virtual void Read(void* ar);
    std::wstring PrintToLogMessage_data;
    short level;
};
}

// FUNCTION: 0x00525A90
void GUI::PrintToLogMessage::Read(void* ar)
{
    ((Archive*)ar)->Slot5(&this->PrintToLogMessage_data);
    ((Archive*)ar)->Slot11(&this->level);
}
