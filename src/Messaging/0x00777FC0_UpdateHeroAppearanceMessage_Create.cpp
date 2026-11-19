namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
};
}

class UpdateHeroAppearanceMessage : public Messages::GameMessage {
public:
    UpdateHeroAppearanceMessage() : unk4(0), unk8(0), unkC(0) {}
    static void * Create();
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read(void* stream);
    int unk4;
    int unk8;
    int unkC;
};

// FUNCTION: 0x00777FC0
void * UpdateHeroAppearanceMessage::Create()
{
    return new UpdateHeroAppearanceMessage();
}
