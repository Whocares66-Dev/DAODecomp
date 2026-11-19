// Candidate for 0x00736530 CharGenSelectNameMessage::Clone. Check: python tools/daocheck.py <this file>

void* operator_new(unsigned int size);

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

class CharGenSelectNameMessage : public Messages::GameMessage {
public:
    CharGenSelectNameMessage(const CharGenSelectNameMessage& other) : Messages::GameMessage(other), data4(other.data4) {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    int data4;
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x00736530
void* CharGenSelectNameMessage::Clone()
{
    return new CharGenSelectNameMessage(*this);
}
