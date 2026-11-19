namespace std {
class wstring {
public:
    wstring(const wstring& source);
    ~wstring();
    int pad[6];
};
}

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
};
}

namespace GUI {
class GoToQuestMessage : public Messages::Message {
public:
    GoToQuestMessage();
    GoToQuestMessage(const GoToQuestMessage& other);
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual ~GoToQuestMessage() {}
    virtual void Read(void* ar);
    static void* CreateDefault();
    std::wstring text;
    int pad2[1];
    unsigned char flag;
};
}

// FUNCTION: 0x00607520
void* GUI::GoToQuestMessage::CreateDefault()
{
    return new GoToQuestMessage();
}
