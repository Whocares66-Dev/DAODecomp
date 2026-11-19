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
class GameMessage {
public:
    static ClassInfo s_classInfo;
};
}

class UnselectPartyMemberMessage : public Messages::GameMessage {
public:
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read(void* stream);
    static Messages::ClassInfo s_classInfo;
    unsigned char field4;
};

// FUNCTION: 0x00765B80
void * UnselectPartyMemberMessage::GetName()
{
    static std::wstring s_name(L"UnselectPartyMemberMessage");
    return &s_name;
}
