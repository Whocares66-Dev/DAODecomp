// Candidate for 0x0072A370 TestMessage::Clone.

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
    TestMessage(const TestMessage& other) : Messages::Message(other) {
        field4 = other.field4;
    }
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    int field4;
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x0072A370
void* TestMessage::Clone()
{
    TestMessage* p = new TestMessage(*this);
    return p;
}
