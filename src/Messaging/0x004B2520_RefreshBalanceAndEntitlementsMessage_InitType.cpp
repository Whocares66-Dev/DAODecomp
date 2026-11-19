// Candidate for 0x004744E0 RefreshBalanceAndEntitlementsMessage::InitType.

struct ClassInfo {
    int unk0;
    void* parent;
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

class RefreshBalanceAndEntitlementsMessage : public Messages::Message {
public:
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

// FUNCTION: 0x004B2520
void * RefreshBalanceAndEntitlementsMessage::InitType()
{
    if ((RefreshBalanceAndEntitlementsMessage::GetType::s_guard & 1) == 0) {
        RefreshBalanceAndEntitlementsMessage::GetType::s_guard = RefreshBalanceAndEntitlementsMessage::GetType::s_guard | 1;
        RefreshBalanceAndEntitlementsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void *)0x1;
}
