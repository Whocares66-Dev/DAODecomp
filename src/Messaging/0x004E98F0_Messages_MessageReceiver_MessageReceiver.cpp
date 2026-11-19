// Candidate for 0x004E98F0 Messages::MessageReceiver::~MessageReceiver.

namespace Messages {
class MessageReceiver;
}

class MessageRegistry {
public:
    static MessageRegistry* Get();
    void FUN_004D8970(Messages::MessageReceiver* p);
};

namespace Messages {
class MessageReceiver {
public:
    virtual void GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
};
}

// FUNCTION: 0x004E98F0
Messages::MessageReceiver::~MessageReceiver()
{
    MessageRegistry::Get()->FUN_004D8970(this);
}
