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

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

class HideAbilityHeaderMessage : public Messages::GameMessage {
public:
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x0077F9B0
void * HideAbilityHeaderMessage::GetName()
{
    static std::wstring s_name(L"HideAbilityHeaderMessage");
    return &s_name;
}
