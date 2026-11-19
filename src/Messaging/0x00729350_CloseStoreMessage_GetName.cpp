namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

class CloseStoreMessage : public Messages::Message {
public:
    CloseStoreMessage(const CloseStoreMessage& other) : Messages::Message(other) {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static void* Create();
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x00729350
void* CloseStoreMessage::GetName()
{
    static std::wstring s_name(L"CloseStoreMessage");
    return &s_name;
}
