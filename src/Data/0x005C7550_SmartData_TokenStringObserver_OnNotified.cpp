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
    int pad14[0x30 / 4 - 5];
    bool resolved;
    bool dirty;
    bool singlePath;
    void* finalAttribute;
};
}

// FUNCTION: 0x005C7550
void SmartData::TokenStringObserver::OnNotified(void* attribute) {
    dirty = true;
    if (singlePath && attribute != finalAttribute) {
        finalAttribute = 0;
        resolved = false;
        dirty = true;
    }
}
