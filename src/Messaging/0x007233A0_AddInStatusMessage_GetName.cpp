namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    void* p; int a, b, c;
};
}

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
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
    static ClassInfo s_classInfo;
};
}

class AddInStatusMessage : public Messages::Message {
public:
    AddInStatusMessage();
    AddInStatusMessage(const AddInStatusMessage& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~AddInStatusMessage() {}
    virtual void * GetName();
    std::wstring name;
    int unk14[3];
    static void* Create();
};

// FUNCTION: 0x007233A0
void* AddInStatusMessage::GetName()
{
    static std::wstring s_name(L"AddInStatusMessage");
    return &s_name;
}
