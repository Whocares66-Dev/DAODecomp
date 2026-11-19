namespace Messages {
class MessageReceiver {
public:
    MessageReceiver();
    virtual void GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};

class Observer {
public:
    Observer();
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    MessageObserver();
    MessageObserver(const MessageObserver& other);
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

// FUNCTION: 0x004C5270
void* Messages::MessageObserver::Clone()
{
    return new Messages::MessageObserver(*this);
}
