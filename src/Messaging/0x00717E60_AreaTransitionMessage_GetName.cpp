namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

namespace Messages {
class GameMessage {
public:
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void * vf0C();
    virtual ~GameMessage();
    virtual void Read_UInt(void* stream);
};
}

class AreaTransitionMessage : public Messages::GameMessage {
public:
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~AreaTransitionMessage();
    virtual void Read_UInt(void* stream);
    std::wstring fromAreaTag;
    int toPinIndex;
};

// FUNCTION: 0x00717E60
void * AreaTransitionMessage::GetName()
{
    static std::wstring s_name(L"AreaTransitionMessage");
    return &s_name;
}
