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
    Message(const Message& other);
    static ClassInfo s_classInfo;
    static int s_instanceCount;
};
}

class FilterScreenshotListMessage : public Messages::Message {
public:
    FilterScreenshotListMessage(const FilterScreenshotListMessage& other)
        : Messages::Message(other), unk4(other.unk4) {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    int unk4;
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

// FUNCTION: 0x00621B70
void * FilterScreenshotListMessage::Clone()
{
    return new FilterScreenshotListMessage(*this);
}
