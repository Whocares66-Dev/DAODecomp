namespace std {
template<class T> struct vector {
    int pad[4];
    vector(const vector& other);
    ~vector();
};
}

namespace Messages {
class MessageReceiver {
public:
    MessageReceiver(const MessageReceiver& source);
    virtual void GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};

class Observer {
public:
    Observer(const std::vector<unsigned int>& other) : observed(other) {}
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    std::vector<unsigned int> observed;
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    MessageObserver(const MessageObserver& source);
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

__forceinline const std::vector<unsigned int>* SrcObserved(const Messages::MessageObserver* s)
{
    int iVar1 = 0;
    if (s != 0) {
        iVar1 = (int)s + 8;
    }
    return (const std::vector<unsigned int>*)(iVar1 + 4);
}

// FUNCTION: 0x004C51F0
Messages::MessageObserver::MessageObserver(const MessageObserver& source)
    : MessageReceiver(source), Observer(*SrcObserved(&source))
{
}
