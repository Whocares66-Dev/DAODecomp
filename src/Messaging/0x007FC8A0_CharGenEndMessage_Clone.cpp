// Candidate for 0x007FC8A0 CharGenEndMessage::Clone.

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
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

void* operator_new(unsigned int size);

class CharGenEndMessage : public Messages::GameMessage {
public:
    CharGenEndMessage(const CharGenEndMessage& other) : Messages::GameMessage(other) {
        unk4 = other.unk4;
        unk8 = other.unk8;
        unkC = other.unkC;
    }
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void Read_UInt(void* stream);
    int unk4;
    int unk8;
    int unkC;
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x007FC8A0
void* CharGenEndMessage::Clone()
{
    return new CharGenEndMessage(*this);
}
