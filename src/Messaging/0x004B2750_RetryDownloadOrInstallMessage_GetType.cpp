// Candidate for 0x004B2750 RetryDownloadOrInstallMessage::GetType.

struct ClassInfoRecord {
    void* unk0;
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
    static ClassInfoRecord s_classInfo;
};
}

class RetryDownloadOrInstallMessage : public Messages::Message {
public:
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static ClassInfoRecord s_classInfo;
};

// FUNCTION: 0x004B2750
void * RetryDownloadOrInstallMessage::GetType()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}
