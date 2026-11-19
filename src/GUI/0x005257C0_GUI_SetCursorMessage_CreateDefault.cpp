// Candidate for 0x005257C0 GUI::SetCursorMessage::CreateDefault.

namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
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
    virtual void Read_UInt(void* stream);
    static int s_instanceCount;
};
}

namespace GUI {
class SetCursorMessage : public Messages::Message {
public:
    SetCursorMessage();
    SetCursorMessage(const SetCursorMessage& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    virtual void Read_UInt(void* stream);
    std::wstring text;
    int unk1C[6];
    static void* CreateDefault();
};
}

// FUNCTION: 0x005257C0
void* GUI::SetCursorMessage::CreateDefault()
{
    return new SetCursorMessage();
}
