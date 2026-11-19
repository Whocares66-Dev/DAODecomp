namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf3();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
};
}

class CharGenStartAppearanceSceneMessage : public Messages::GameMessage {
public:
    CharGenStartAppearanceSceneMessage(const CharGenStartAppearanceSceneMessage& other)
        : Messages::GameMessage(other) {
        field4 = other.field4;
        field8 = other.field8;
    }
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

// FUNCTION: 0x00736430
void* CharGenStartAppearanceSceneMessage::Clone()
{
    return new CharGenStartAppearanceSceneMessage(*this);
}
