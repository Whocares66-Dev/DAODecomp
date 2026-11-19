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

class CharGenAssignAbilityMessage : public Messages::GameMessage {
public:
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read(void* stream);
    static Messages::ClassInfo s_classInfo;
    int unk4;
    int unk8;
    int unkC;
};

// FUNCTION: 0x007FC3C0
void* CharGenAssignAbilityMessage::GetName()
{
    static std::wstring s_name(L"CharGenAssignAbilityMessage");
    return &s_name;
}
