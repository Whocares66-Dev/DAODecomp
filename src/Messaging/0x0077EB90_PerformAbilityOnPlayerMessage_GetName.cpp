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
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

class PerformAbilityOnPlayerMessage : public Messages::GameMessage {
public:
    void* GetType();
    void* Clone();
    void* InitType();
    virtual void vf0C();
    virtual void vf10();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x0077EB90
void* PerformAbilityOnPlayerMessage::GetName()
{
    static std::wstring s_name(L"PerformAbilityOnPlayerMessage");
    return &s_name;
}
