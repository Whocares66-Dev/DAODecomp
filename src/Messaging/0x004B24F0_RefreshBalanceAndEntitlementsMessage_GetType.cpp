// Candidate for 0x004B24F0 RefreshBalanceAndEntitlementsMessage::GetType.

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
};

// FUNCTION: 0x004B24F0
void * RefreshBalanceAndEntitlementsMessage::GetType()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        RefreshBalanceAndEntitlementsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &RefreshBalanceAndEntitlementsMessage::s_classInfo;
}
