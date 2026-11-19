// Candidate for 0x007776D0 ToggleFullScreenGUIMessage::Create.

namespace std {
struct wstring {
    wstring();
    ~wstring();
    int pad[7];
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

class ToggleFullScreenGUIMessage : public Messages::Message {
public:
    ToggleFullScreenGUIMessage();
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
    static void * Create();
};

// FUNCTION: 0x007776D0
void * ToggleFullScreenGUIMessage::Create()
{
    return new ToggleFullScreenGUIMessage();
}
