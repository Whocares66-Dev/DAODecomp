namespace std {
class wstring {
public:
    int unk0[7];
    wstring();
    ~wstring();
};
}

namespace Messages {
class Observer {
public:
    virtual void OnNotified(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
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
    std::wstring text;
    char pad30[0x0C];
    float delay;
    float elapsed;
};
}

namespace SmartData {
class TokenStringReplacer : public SmartData::TokenStringObserver {
public:
    virtual void OnTokenChanged(void* a);
    virtual ~TokenStringReplacer();
    virtual void UpdateValue();
};
}

namespace GUI {
class ScaleformTokenObserver : public SmartData::TokenStringReplacer {
public:
    virtual ~ScaleformTokenObserver();
    virtual void OnTokenChanged(void* value);
    char pad44[0x1C];
    void* movie;
    std::wstring label;
    std::wstring other80;
    unsigned int id;
};
}

// FUNCTION: 0x00524B10
GUI::ScaleformTokenObserver::~ScaleformTokenObserver()
{
}
