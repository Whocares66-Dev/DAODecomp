namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
};
}

class PlaySoundSetEntryMessage : public Messages::GameMessage {
public:
    PlaySoundSetEntryMessage() : Messages::GameMessage() { soundSetId = 0; }
    static void* Create();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();

    int soundSetId;
};

// FUNCTION: 0x00607E20
void* PlaySoundSetEntryMessage::Create()
{
    return new PlaySoundSetEntryMessage();
}
