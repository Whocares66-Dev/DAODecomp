// Candidate for 0x00607CB0 DetachRuneFromItemMessage::Create.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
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

class DetachRuneFromItemMessage : public Messages::GameMessage {
public:
    DetachRuneFromItemMessage() { slotIndex = 0; }
    static void* Create();
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    unsigned int slotIndex;
};

// FUNCTION: 0x00607CB0
void* DetachRuneFromItemMessage::Create()
{
    DetachRuneFromItemMessage* p = new DetachRuneFromItemMessage();
    return p;
}
