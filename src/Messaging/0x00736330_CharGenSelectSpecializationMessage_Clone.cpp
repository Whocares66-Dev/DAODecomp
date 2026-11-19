namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message() {}
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

class CharGenSelectSpecializationMessage : public Messages::GameMessage {
public:
    CharGenSelectSpecializationMessage(const CharGenSelectSpecializationMessage& other)
        : Messages::GameMessage(other)
    {
        unk4 = other.unk4;
        unk8 = other.unk8;
        unkC = other.unkC;
    }
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~CharGenSelectSpecializationMessage() {}
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    int unk4;
    int unk8;
    int unkC;
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x00736330
void* CharGenSelectSpecializationMessage::Clone()
{
    return new CharGenSelectSpecializationMessage(*this);
}
