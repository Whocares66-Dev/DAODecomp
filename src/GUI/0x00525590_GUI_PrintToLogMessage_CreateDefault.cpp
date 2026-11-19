#include <windows.h>

namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& other);
    ~wstring();
};
}

extern std::wstring g_emptyString;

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
    PrintToLogMessage(const PrintToLogMessage& other);
    virtual void GetType();
    virtual void Clone();
    virtual void InitType();
    virtual ~PrintToLogMessage();
    virtual void Read(void* ar);
    std::wstring PrintToLogMessage_data;
    short level;
    static void* CreateDefault();
};
}

// FUNCTION: 0x00525590
void* GUI::PrintToLogMessage::CreateDefault()
{
    return new PrintToLogMessage(g_emptyString, 13);
}
