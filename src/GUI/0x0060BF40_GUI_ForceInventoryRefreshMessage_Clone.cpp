// Candidate for 0x0060BF40 GUI::ForceInventoryRefreshMessage::Clone.

struct ClassInfo {
    int unk0;
    void* parent;
};

namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

namespace GUI {
class ForceInventoryRefreshMessage : public Messages::Message {
public:
    ForceInventoryRefreshMessage() : Messages::Message() {}
    ForceInventoryRefreshMessage(const ForceInventoryRefreshMessage& other) : Messages::Message(other) {}
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void *stream);
    virtual void * GetName();
    static ClassInfo s_classInfo;
    static void* CreateDefault();
};
}

// FUNCTION: 0x0060BF40
void * GUI::ForceInventoryRefreshMessage::Clone()
{
    return new GUI::ForceInventoryRefreshMessage(*this);
}
