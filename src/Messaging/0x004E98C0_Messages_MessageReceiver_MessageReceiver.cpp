// Candidate for 0x004E98C0 Messages::MessageReceiver::MessageReceiver. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Messages {
class MessageReceiver {
public:
    MessageReceiver();
    virtual void GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    bool unk4;
};
}

// FUNCTION: 0x004E98C0
Messages::MessageReceiver::MessageReceiver()
{
    unk4 = true;
}
