// Candidate for 0x0077BA00 ToggleFullScreenGUIMessage::Clone.

namespace std {
struct wstring {
    int raw[5];
    wstring();
    wstring(const wstring& other);
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class ToggleFullScreenGUIMessage : public Messages::Message {
public:
    ToggleFullScreenGUIMessage();
    ToggleFullScreenGUIMessage(const ToggleFullScreenGUIMessage& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~ToggleFullScreenGUIMessage();
    virtual void Read_UInt(void* stream);
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    std::wstring name;
    int unk18[2];
};

// FUNCTION: 0x0077BA00
void * ToggleFullScreenGUIMessage::Clone()
{
    return new ToggleFullScreenGUIMessage(*this);
}
