namespace std {
class wstring {
public:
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
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class LoadExternalSaveMessage : public Messages::Message {
public:
    LoadExternalSaveMessage();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~LoadExternalSaveMessage();
    virtual void Read_UInt(void* stream);
    virtual void vf18();
    virtual void * GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    std::wstring name;
    int pad[6];
};

// FUNCTION: 0x005D4F50
void * LoadExternalSaveMessage::GetName()
{
    static std::wstring s_name(L"LoadExternalSaveMessage");
    return &s_name;
}
