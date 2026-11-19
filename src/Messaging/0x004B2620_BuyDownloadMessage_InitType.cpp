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
    struct GetType {
        static unsigned int s_guard;
    };
    virtual void* GetName();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf10();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};

// FUNCTION: 0x004B2620
void* BuyDownloadMessage::InitType()
{
    if ((BuyDownloadMessage::GetType::s_guard & 1) == 0) {
        BuyDownloadMessage::GetType::s_guard = BuyDownloadMessage::GetType::s_guard | 1;
        BuyDownloadMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void*)0x1;
}
