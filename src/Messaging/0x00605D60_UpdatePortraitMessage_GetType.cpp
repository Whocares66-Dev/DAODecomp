// Candidate for 0x00605D60 UpdatePortraitMessage::GetType.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void *stream);
    static ClassInfo s_classInfo;
};
}

class UpdatePortraitMessage : public Messages::Message {
public:
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x00605D60
void * UpdatePortraitMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        UpdatePortraitMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &UpdatePortraitMessage::s_classInfo;
}
