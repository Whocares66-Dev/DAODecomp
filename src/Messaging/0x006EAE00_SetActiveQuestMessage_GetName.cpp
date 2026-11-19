namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class SetActiveQuestMessage : public Messages::Message {
public:
    SetActiveQuestMessage();
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~SetActiveQuestMessage();
    virtual void Read_UInt(void* stream);
    std::wstring name;
};

// FUNCTION: 0x006EAE00
void * SetActiveQuestMessage::GetName()
{
    static std::wstring s_name(L"SetActiveQuestMessage");
    return &s_name;
}
