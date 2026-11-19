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
    virtual void Read(void* stream);
    static ClassInfo s_classInfo;
};
}

class SelectScreenshotMessage : public Messages::Message {
public:
    SelectScreenshotMessage() : Messages::Message() {
        unk4 = 0;
        unk8 = 0;
    }
    SelectScreenshotMessage(const SelectScreenshotMessage& other) : Messages::Message(other) {
        unk4 = other.unk4;
        unk8 = other.unk8;
    }
    static void* Create();
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read(void* stream);
    int unk4;
    unsigned char unk8;
};

// FUNCTION: 0x00620B90
void* SelectScreenshotMessage::Create()
{
    return new SelectScreenshotMessage();
}
