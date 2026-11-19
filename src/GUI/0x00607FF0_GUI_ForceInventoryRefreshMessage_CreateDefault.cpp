// Candidate for 0x00607FF0 GUI::ForceInventoryRefreshMessage::CreateDefault.

struct ClassInfo {
    int unk0;
    void* parent;
};

namespace Messages {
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

namespace GUI {
class ForceInventoryRefreshMessage : public Messages::Message {
public:
    ForceInventoryRefreshMessage() : Messages::Message() {}
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void *stream);
    virtual void * GetName();
    static ClassInfo s_classInfo;
    static void* CreateDefault();
};
}

// FUNCTION: 0x00607FF0
void* GUI::ForceInventoryRefreshMessage::CreateDefault()
{
    return new GUI::ForceInventoryRefreshMessage();
}
