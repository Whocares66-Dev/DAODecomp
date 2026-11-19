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
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

class SelectPartyMemberUnderCursorMessage : public Messages::GameMessage {
public:
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    void* GetType();
    void* Clone();
    void* InitType();
    void Read_UInt(void* stream);
    static Messages::ClassInfo s_classInfo;
    unsigned char flag4;
};

// FUNCTION: 0x0077D690
void* SelectPartyMemberUnderCursorMessage::GetName()
{
    static std::wstring s_name(L"SelectPartyMemberUnderCursorMessage");
    return &s_name;
}
