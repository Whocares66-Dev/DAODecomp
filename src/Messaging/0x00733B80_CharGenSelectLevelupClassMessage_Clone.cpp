namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    static ClassInfo s_classInfo;
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
};
}

class CharGenSelectLevelupClassMessage : public Messages::GameMessage {
public:
    CharGenSelectLevelupClassMessage(const CharGenSelectLevelupClassMessage& other)
        : Messages::GameMessage(other) {
        unk4 = other.unk4;
        unk8 = other.unk8;
    }
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();

    int unk4;
    int unk8;
};

// FUNCTION: 0x00733B80
void* CharGenSelectLevelupClassMessage::Clone()
{
    return new CharGenSelectLevelupClassMessage(*this);
}
