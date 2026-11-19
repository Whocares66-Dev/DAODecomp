// Candidate for 0x0072A2C0 TestMessage::Create.

void* operator_new(unsigned int size);

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

class TestMessage : public Messages::Message {
public:
    TestMessage() : Messages::Message() {
        field4 = 0;
    }
    TestMessage(const TestMessage& other) : Messages::Message(other) {
        field4 = other.field4;
    }
    static void* Create();
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    int field4;
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x0072A2C0
void* TestMessage::Create()
{
    TestMessage* p = new TestMessage();
    return p;
}
