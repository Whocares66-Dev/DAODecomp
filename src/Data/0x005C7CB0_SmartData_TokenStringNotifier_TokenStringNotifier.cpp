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
    TokenStringObserver(void* path, float delay);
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

class TokenStringNotifier : public TokenStringObserver {
public:
    TokenStringNotifier(void* path, void* arg2, void* arg3);
    virtual ~TokenStringNotifier();
    virtual void Notify();
    void* unk44;
    void* unk48;
};
}

// FUNCTION: 0x005C7CB0
SmartData::TokenStringNotifier::TokenStringNotifier(void* path, void* arg2, void* arg3)
    : TokenStringObserver(path, 0.0f)
{
    unk44 = arg2;
    unk48 = arg3;
}
