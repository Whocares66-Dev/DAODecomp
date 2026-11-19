// Candidate for 0x00620E30 FilterScreenshotListMessage::Create.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

class FilterScreenshotListMessage : public Messages::Message {
public:
    FilterScreenshotListMessage() : unk4(0) {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static void * Create();
    int unk4;
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x00620E30
void * FilterScreenshotListMessage::Create()
{
    return new FilterScreenshotListMessage();
}
