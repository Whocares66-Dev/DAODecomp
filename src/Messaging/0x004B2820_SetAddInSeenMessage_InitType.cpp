struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

namespace Messages {
class Message {
public:
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

class SetAddInSeenMessage : public Messages::Message {
public:
    struct GetType {
        static unsigned int s_guard;
    };
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};

// FUNCTION: 0x004B2820
void * SetAddInSeenMessage::InitType()
{
    if ((SetAddInSeenMessage::GetType::s_guard & 1) == 0) {
        SetAddInSeenMessage::GetType::s_guard = SetAddInSeenMessage::GetType::s_guard | 1;
        SetAddInSeenMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void *)0x1;
}
