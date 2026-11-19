namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class GameMessage {
public:
};
}

class SaveGameMessage : public Messages::GameMessage {
public:
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    virtual void Read(void* stream);
};

// FUNCTION: 0x005D4D60
void * SaveGameMessage::GetName()
{
    static std::wstring s_name(L"SaveGameMessage");
    return &s_name;
}
