namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[4];
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

namespace GUI {
class GoToCodexMessage : public Messages::Message {
public:
    GoToCodexMessage();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual ~GoToCodexMessage();
    virtual void Read_UInt(void* ar);
    virtual void* GetName();
    std::wstring text;
    int unk14[3];
    static void* CreateDefault();
};
}

// FUNCTION: 0x00607590
void* GUI::GoToCodexMessage::CreateDefault()
{
    return new GoToCodexMessage();
}
