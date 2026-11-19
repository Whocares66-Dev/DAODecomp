// Candidate for 0x004B30C0 RetryDownloadOrInstallMessage::Create.

struct ClassInfoRecord {
    void* unk0;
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
    static ClassInfoRecord s_classInfo;
};
}

class RetryDownloadOrInstallMessage : public Messages::Message {
public:
    RetryDownloadOrInstallMessage() : Messages::Message(), unk4(0) {}
    RetryDownloadOrInstallMessage(const RetryDownloadOrInstallMessage& other) : Messages::Message(other), unk4(other.unk4) {}
    static void* Create();
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static ClassInfoRecord s_classInfo;
    void* unk4;
};

// FUNCTION: 0x004B30C0
void* RetryDownloadOrInstallMessage::Create()
{
    return new RetryDownloadOrInstallMessage();
}
