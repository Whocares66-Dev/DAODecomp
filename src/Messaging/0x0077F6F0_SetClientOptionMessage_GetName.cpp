namespace std {
class wstring {
public:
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

class SetClientOptionMessage : public Messages::GameMessage {
public:
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~SetClientOptionMessage();
    virtual void Read(void* stream);
};

// FUNCTION: 0x0077F6F0
void * SetClientOptionMessage::GetName()
{
    static std::wstring s_name(L"SetClientOptionMessage");
    return &s_name;
}
