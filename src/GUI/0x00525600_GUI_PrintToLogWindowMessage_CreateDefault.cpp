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
    Message(const Message& other);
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
    GUIMessage(const GUIMessage& other) : Messages::Message(other) {}
};

class PrintToLogWindowMessage : public GUI::GUIMessage {
public:
    PrintToLogWindowMessage(const PrintToLogWindowMessage& other);
    PrintToLogWindowMessage(const std::wstring& text, const std::wstring& logType, bool flag);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual ~PrintToLogWindowMessage();
    virtual void Read(void* archive);
    std::wstring text4;
    std::wstring text20;
    bool unk3C;
    static void* CreateDefault();
};
}

// FUNCTION: 0x00525600
void* GUI::PrintToLogWindowMessage::CreateDefault()
{
    return new PrintToLogWindowMessage(g_emptyString, g_emptyString, true);
}
