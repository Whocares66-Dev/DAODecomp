namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
};
}

class SetQuickslotMessage : public Messages::Message {
public:
    SetQuickslotMessage();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~SetQuickslotMessage();
    virtual void Read(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();

    int unk4;
    int unk8;
    int unkC;
    std::wstring text10;
    std::wstring text2C;
};

// FUNCTION: 0x0070C2D0
void* SetQuickslotMessage::GetName()
{
    static std::wstring s_name(L"SetQuickslotMessage");
    return &s_name;
}
