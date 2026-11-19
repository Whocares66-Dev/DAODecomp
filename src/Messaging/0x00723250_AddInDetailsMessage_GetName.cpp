namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[6];
};
}

namespace Messages {
class Message {
public:
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    int unk4;
};
}

class AddInDetailsMessage : public Messages::Message {
public:
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    std::wstring name;
    int unk1C;
};

// FUNCTION: 0x00723250
void * AddInDetailsMessage::GetName()
{
    static std::wstring s_name(L"AddInDetailsMessage");
    return &s_name;
}
