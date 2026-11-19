namespace Messages {
class Observer {
public:
    virtual void OnNotified(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};
}

namespace SmartData {
class TokenStringObserver : public Messages::Observer {
public:
    virtual void OnNotified(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~TokenStringObserver();
    int text[7];
    bool resolved;
    bool dirty;
    bool singlePath;
    void* finalAttribute;
    int unk38;
    float delay;
    float elapsed;
};

class Pending {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Release(int flag);
};

class TokenStringNotifier : public TokenStringObserver {
public:
    virtual ~TokenStringNotifier();
    virtual void Notify();
    Pending* unk44;
    void* unk48;
};
}

// FUNCTION: 0x005C76E0
SmartData::TokenStringNotifier::~TokenStringNotifier()
{
    if (unk44) {
        unk44->Release(1);
    }
}
