namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
    char pad[0x18];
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

class SelectNextUsableObjectMessage : public Messages::GameMessage {
public:
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x0077B6F0
void * SelectNextUsableObjectMessage::GetName()
{
    static std::wstring s_name(L"SelectNextUsableObjectMessage");
    return &s_name;
}
