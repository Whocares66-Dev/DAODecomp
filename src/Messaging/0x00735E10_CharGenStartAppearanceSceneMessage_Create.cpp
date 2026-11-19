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
class GameMessage : public Message {
public:
};
}

class CharGenStartAppearanceSceneMessage : public Messages::GameMessage {
public:
    CharGenStartAppearanceSceneMessage()
        : Messages::GameMessage() {
        field4 = 0;
        field8 = 0;
    }
    static void * Create(void);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    int field4;
    int field8;
};

// FUNCTION: 0x00735E10
void * CharGenStartAppearanceSceneMessage::Create(void)
{
    return new CharGenStartAppearanceSceneMessage();
}
