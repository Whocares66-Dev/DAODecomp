// Candidate for 0x004B2EF0 RefreshBalanceAndEntitlementsMessage::Create.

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

class RefreshBalanceAndEntitlementsMessage : public Messages::Message {
public:
    RefreshBalanceAndEntitlementsMessage() {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static void * Create();
    static ClassInfo s_classInfo;
};

void* operator_new(unsigned int size);

// FUNCTION: 0x004B2EF0
void * RefreshBalanceAndEntitlementsMessage::Create()
{
    RefreshBalanceAndEntitlementsMessage* p = new RefreshBalanceAndEntitlementsMessage();
    return p;
}
