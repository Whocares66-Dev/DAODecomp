// Candidate for 0x00525020 GUI::PrintToConsoleMessage::PrintToConsoleMessage(const PrintToConsoleMessage&).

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
    Message(const Message& other);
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
    GUIMessage(const GUIMessage& other) : Messages::Message(other) {}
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

// FUNCTION: 0x00525020
GUI::PrintToConsoleMessage::PrintToConsoleMessage(const PrintToConsoleMessage& other)
    : GUI::GUIMessage(other), text(other.text)
{
    this->kind = other.kind;
    this->seconds = other.seconds;
}
