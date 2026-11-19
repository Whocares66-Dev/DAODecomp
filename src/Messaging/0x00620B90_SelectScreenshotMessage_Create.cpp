namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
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
    SelectScreenshotMessage();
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

SelectScreenshotMessage::SelectScreenshotMessage()
    : Messages::Message()
{
    unk4 = 0;
    unk8 = 0;
}
