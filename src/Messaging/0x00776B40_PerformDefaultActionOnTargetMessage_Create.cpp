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
    virtual void vf14();
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

class PerformDefaultActionOnTargetMessage : public Messages::GameMessage {
public:
    PerformDefaultActionOnTargetMessage() : Messages::GameMessage() {}
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static Messages::ClassInfo s_classInfo;
    static void* Create();
};

void* operator_new(unsigned int size);

// FUNCTION: 0x00776B40
void* PerformDefaultActionOnTargetMessage::Create()
{
    return new PerformDefaultActionOnTargetMessage();
}
