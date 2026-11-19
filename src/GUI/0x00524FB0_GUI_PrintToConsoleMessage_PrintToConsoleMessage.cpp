// Candidate for 0x00524FB0 GUI::PrintToConsoleMessage::PrintToConsoleMessage.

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

// FUNCTION: 0x00524FB0
GUI::PrintToConsoleMessage::PrintToConsoleMessage(const std::wstring& text, int kind, float seconds)
    : text(text)
{
    this->kind = kind;
    this->seconds = seconds;
}
