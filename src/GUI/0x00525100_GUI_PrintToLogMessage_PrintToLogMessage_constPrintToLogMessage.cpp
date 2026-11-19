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
    Message(const Message& other);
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
    PrintToLogMessage(const PrintToLogMessage& other);
    virtual void GetType();
    virtual void Clone();
    virtual void InitType();
    virtual ~PrintToLogMessage();
    virtual void Read(void* ar);
    std::wstring PrintToLogMessage_data;
    short level;
};
}

// FUNCTION: 0x00525100
GUI::PrintToLogMessage::PrintToLogMessage(const PrintToLogMessage& other)
    : GUI::GUIMessage(other), PrintToLogMessage_data(other.PrintToLogMessage_data), level(other.level)
{
}
