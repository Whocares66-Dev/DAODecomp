namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    GameMessage(const GameMessage& other) : Message(other) {}
    GameMessage() {}
    static ClassInfo s_classInfo;
};
}

class ClearChanterBoardMessage : public Messages::GameMessage {
public:
    ClearChanterBoardMessage() {}
    ClearChanterBoardMessage(const ClearChanterBoardMessage& other) : Messages::GameMessage(other) {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static void* Create();
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x0077DB60
void* ClearChanterBoardMessage::Clone()
{
    return new ClearChanterBoardMessage(*this);
}
