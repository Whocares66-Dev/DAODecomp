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
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
    GameMessage() {}
};
}

class MoveCharacterToLocationMessage : public Messages::GameMessage {
public:
    MoveCharacterToLocationMessage() {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static void* Create();
};

// FUNCTION: 0x00779E60
void* MoveCharacterToLocationMessage::GetName()
{
    static std::wstring s_name(L"MoveCharacterToLocationMessage");
    return &s_name;
}
