#include <new>

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    char pad0[0x14];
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
    virtual void Read_UInt(void*stream);
};
}

class RimLoadedMessage : public Messages::Message {
public:
    RimLoadedMessage();
    RimLoadedMessage(const RimLoadedMessage& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void*stream);
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    std::wstring unk4;
    int unk18;
    int unk1C;
    static void * Create();
};

// FUNCTION: 0x0077E490
void * RimLoadedMessage::GetName()
{
    static std::wstring s_name(L"RimLoadedMessage");
    return &s_name;
}
