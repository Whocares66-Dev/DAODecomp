namespace std {
class wstring {
public:
    wstring(const wstring& other);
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

class SetFullScreenGUIMessage : public Messages::Message {
public:
    SetFullScreenGUIMessage(const std::wstring& n);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~SetFullScreenGUIMessage();
    virtual void Read_UInt(void* stream);
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    std::wstring name;
};

// FUNCTION: 0x00605DB0
SetFullScreenGUIMessage::SetFullScreenGUIMessage(const std::wstring& n)
    : Messages::Message(), name(n)
{
}
