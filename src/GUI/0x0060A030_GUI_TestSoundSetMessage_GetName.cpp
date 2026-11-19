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
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

namespace GUI {
class TestSoundSetMessage : public Messages::Message {
public:
    TestSoundSetMessage(const TestSoundSetMessage& other) : Messages::Message(other) { unk4 = other.unk4; }
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    int unk4;
};
}

// FUNCTION: 0x0060A030
void* GUI::TestSoundSetMessage::GetName()
{
    static std::wstring s_name(L"TestSoundSetMessage");
    return &s_name;
}
