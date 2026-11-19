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
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual void Read_UInt(void* stream);
};
}

class DeleteHeroMessage : public Messages::GameMessage {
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
    int field_0x4;
};

// FUNCTION: 0x0077C5D0
void * DeleteHeroMessage::GetName()
{
    static std::wstring s_name(L"DeleteHeroMessage");
    return &s_name;
}
