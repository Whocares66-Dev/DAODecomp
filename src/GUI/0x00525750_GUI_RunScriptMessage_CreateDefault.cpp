namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    wchar_t* buf;
    unsigned int len;
    unsigned int res;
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
class RunScriptMessage : public Messages::Message {
public:
    RunScriptMessage();
    RunScriptMessage(const RunScriptMessage& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~RunScriptMessage();
    virtual void Read_UInt(void* stream);
    static void* CreateDefault();
    std::wstring scriptText;
    int unk10[4];
};
}

// FUNCTION: 0x00525750
void* GUI::RunScriptMessage::CreateDefault()
{
    return new RunScriptMessage();
}
