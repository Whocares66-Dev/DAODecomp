namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class SetCameraPresetMessage : public Messages::Message {
public:
    SetCameraPresetMessage() : Messages::Message() {
        unk4 = 0;
    }
    static void* Create();
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    int unk4;
};

// FUNCTION: 0x007B1970
void* SetCameraPresetMessage::Create()
{
    return new SetCameraPresetMessage();
}
