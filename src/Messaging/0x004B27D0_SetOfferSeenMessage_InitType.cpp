// Candidate for 0x004B27D0 SetOfferSeenMessage::InitType.

struct ClassInfo {
    int unk0;
    void* parent;
};

namespace Messages {
class Message {
public:
    static ClassInfo s_classInfo;
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class SetOfferSeenMessage : public Messages::Message {
public:
    struct GetType {
        static unsigned int s_guard;
    };
    static ClassInfo s_classInfo;
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
};

// FUNCTION: 0x004B27D0
void * SetOfferSeenMessage::InitType()
{
    if ((SetOfferSeenMessage::GetType::s_guard & 1) == 0) {
        SetOfferSeenMessage::GetType::s_guard = SetOfferSeenMessage::GetType::s_guard | 1;
        SetOfferSeenMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void*)1;
}
