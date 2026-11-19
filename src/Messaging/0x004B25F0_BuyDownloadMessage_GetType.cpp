// Candidate for 0x004B25F0 BuyDownloadMessage::GetType.

struct ClassInfo {
    void* type;
    ClassInfo* parent;
};

namespace Messages {
class Message {
public:
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

class BuyDownloadMessage : public Messages::Message {
public:
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf10();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};

// FUNCTION: 0x004B25F0
void* BuyDownloadMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        BuyDownloadMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &BuyDownloadMessage::s_classInfo;
}
