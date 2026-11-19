#include <windows.h>

namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& other);
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void GetType();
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

class PrintToLogMessage : public GUI::GUIMessage {
public:
    PrintToLogMessage(const std::wstring& text, short level);
    PrintToLogMessage(const PrintToLogMessage& other);
    virtual void GetType();
    virtual PrintToLogMessage* Clone();
    virtual void InitType();
    virtual ~PrintToLogMessage();
    virtual void Read(void* ar);
    std::wstring PrintToLogMessage_data;
    short level;
};
}

// FUNCTION: 0x005259C0
GUI::PrintToLogMessage* GUI::PrintToLogMessage::Clone()
{
    return new PrintToLogMessage(*this);
}
