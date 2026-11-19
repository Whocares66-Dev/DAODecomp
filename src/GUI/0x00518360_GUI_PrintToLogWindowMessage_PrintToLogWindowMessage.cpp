namespace std {
class wstring {
public:
    wstring(const wstring& other);
    ~wstring();
    int data[7];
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
};
}

namespace GUI {
class GUIMessage : public Messages::Message {
public:
};

class PrintToLogWindowMessage : public GUI::GUIMessage {
public:
    PrintToLogWindowMessage(const std::wstring& text, const std::wstring& logType, bool flag);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual ~PrintToLogWindowMessage();
    virtual void Read(void* archive);
    std::wstring text4;
    std::wstring text20;
    bool unk3C;
};
}

// FUNCTION: 0x00518360
GUI::PrintToLogWindowMessage::PrintToLogWindowMessage(const std::wstring& text, const std::wstring& logType, bool flag)
    : text4(text), text20(logType)
{
    unk3C = flag;
}
