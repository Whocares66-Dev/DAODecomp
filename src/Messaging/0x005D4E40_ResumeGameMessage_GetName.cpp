namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
    int unk[7];
};
}

namespace Messages {
class GameMessage {
public:
};
}

class ResumeGameMessage : public Messages::GameMessage {
public:
    ResumeGameMessage() {}
    virtual void vf18();
    virtual void * GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static void * Create();
};

// FUNCTION: 0x005D4E40
void * ResumeGameMessage::GetName()
{
    static std::wstring s_name(L"ResumeGameMessage");
    return &s_name;
}
