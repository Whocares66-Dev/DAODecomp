namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class OnMinimapScaleChangedMessage : public Messages::Message {
public:
    OnMinimapScaleChangedMessage() { unk4 = 0.0f; }
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    static void* Create();
    float unk4;
};

// FUNCTION: 0x0067A880
void* OnMinimapScaleChangedMessage::Create()
{
    return new OnMinimapScaleChangedMessage();
}
