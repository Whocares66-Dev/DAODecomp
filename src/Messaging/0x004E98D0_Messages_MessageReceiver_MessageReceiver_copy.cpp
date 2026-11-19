// Candidate for 0x004E98D0 Messages::MessageReceiver::MessageReceiver_copy. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Messages {
class MessageReceiver {
public:
    MessageReceiver(const MessageReceiver& source);
    virtual void GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
};
}

// FUNCTION: 0x004E98D0
Messages::MessageReceiver::MessageReceiver(const Messages::MessageReceiver& source)
{
}
