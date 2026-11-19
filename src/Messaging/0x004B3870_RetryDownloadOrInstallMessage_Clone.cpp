// Candidate for 0x004B3870 RetryDownloadOrInstallMessage::Clone.

struct ClassInfoRecord {
    void* unk0;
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
    static ClassInfoRecord s_classInfo;
};
}

class RetryDownloadOrInstallMessage : public Messages::Message {
public:
    RetryDownloadOrInstallMessage(const RetryDownloadOrInstallMessage& other) : Messages::Message(other), unk4(other.unk4) {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static ClassInfoRecord s_classInfo;
    void* unk4;
};

// FUNCTION: 0x004B3870
void * RetryDownloadOrInstallMessage::Clone()
{
    return new RetryDownloadOrInstallMessage(*this);
}
