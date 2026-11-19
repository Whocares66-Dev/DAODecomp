namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void *stream);
};
}

namespace std {
struct wstring {
    wstring();
    ~wstring();
    int pad[4];
};
}

class PushGUIScreenMessage : public Messages::Message {
public:
    PushGUIScreenMessage();
    PushGUIScreenMessage(const PushGUIScreenMessage& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~PushGUIScreenMessage();
    virtual void Read_UInt(void* stream);
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    std::wstring name;
    int unk14[3];
    static void * Create();
};

// FUNCTION: 0x0051CB10
void * PushGUIScreenMessage::Clone()
{
    return new PushGUIScreenMessage(*this);
}
