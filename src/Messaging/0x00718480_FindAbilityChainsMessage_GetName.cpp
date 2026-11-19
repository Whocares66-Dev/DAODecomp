namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class GameMessage {
public:
};
}

class FindAbilityChainsMessage : public Messages::GameMessage {
public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual void vf10();
    virtual void Read(void* stream);
    virtual void* GetName();
};

// FUNCTION: 0x00718480
void* FindAbilityChainsMessage::GetName()
{
    static std::wstring s_name(L"FindAbilityChainsMessage");
    return &s_name;
}
