namespace Messages {
class MessageReceiver {
public:
    virtual void v0();
    virtual void v1();
    virtual int vf();
    int CallInitMessageReceiver();
};
}
// FUNCTION: 0x00692DF0
int Messages::MessageReceiver::CallInitMessageReceiver()
{
    return vf();
}
