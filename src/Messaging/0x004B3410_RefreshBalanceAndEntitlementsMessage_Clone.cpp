// Candidate for 0x004B3410 RefreshBalanceAndEntitlementsMessage::Clone.

struct ClassInfo {
    int unk0;
    void* parent;
};

namespace Messages {
class Message {
public:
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

class RefreshBalanceAndEntitlementsMessage : public Messages::Message {
public:
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static ClassInfo s_classInfo;
};

// FUNCTION: 0x004B3410
void * RefreshBalanceAndEntitlementsMessage::Clone()
{
    RefreshBalanceAndEntitlementsMessage* p = new RefreshBalanceAndEntitlementsMessage(*this);
    return p;
}
