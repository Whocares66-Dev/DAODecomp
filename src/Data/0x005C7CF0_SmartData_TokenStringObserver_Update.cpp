namespace Messages {
class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    void StopObservingAll();
    int observedPad[4];
};
}

namespace SmartData {
class TokenStringObserver : public Messages::Observer {
public:
    virtual void UpdateValue();
    virtual void OnNotified(void* attribute);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~TokenStringObserver();
    void Resolve(void* skipOwner);
    void Update(float dt);
    static bool s_updateEnabled;
    int pad14[0x30 / 4 - 5];
    bool resolved;
    bool dirty;
    bool singlePath;
    char pad33;
    void* finalAttribute;
    int unk38;
    float delay;
    float elapsed;
};
}

// FUNCTION: 0x005C7CF0
void SmartData::TokenStringObserver::Update(float dt)
{
    if (!s_updateEnabled || !dirty) {
        return;
    }
    float zero = 0.0f;
    if (delay > zero) {
        elapsed = elapsed + dt;
        if (!(delay <= elapsed)) {
            return;
        }
        elapsed = zero;
    }
    if (!resolved) {
        Resolve(0);
        dirty = false;
        return;
    }
    UpdateValue();
    dirty = false;
}
