namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
};
class GameMessage : public Message {
public:
};
}

class UnequipItemMessage : public Messages::GameMessage {
public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~UnequipItemMessage();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    int unk4;
};

// FUNCTION: 0x0077CCE0
void* UnequipItemMessage::GetName()
{
    static std::wstring s_name(L"UnequipItemMessage");
    return &s_name;
}
