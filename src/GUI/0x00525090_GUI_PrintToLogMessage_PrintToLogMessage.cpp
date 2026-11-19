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
    PrintToLogMessage(const std::wstring& text, short level);
    virtual void GetType();
    virtual void Clone();
    virtual void InitType();
    virtual ~PrintToLogMessage();
    virtual void Read(void* ar);
    std::wstring PrintToLogMessage_data;
    short level;
};
}

// FUNCTION: 0x00525090
GUI::PrintToLogMessage::PrintToLogMessage(const std::wstring& text, short level)
    : GUI::GUIMessage(), PrintToLogMessage_data(text), level(level)
{
}
