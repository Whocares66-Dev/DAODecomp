// Candidate for 0x00524B80 GUI::ScaleformTokenObserver::Rebind. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
class wstring {
public:
    int unk0[7];
    wstring& operator=(const wstring& other);
};
}

namespace Messages {
class Observer {
public:
    virtual void OnNotify(void* message) = 0;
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
    void Refresh();
    std::wstring text;
    char pad30[0x0C];
    float delay;
    float elapsed;
};
}

namespace SmartData {
class TokenStringReplacer : public SmartData::TokenStringObserver {
public:
    virtual ~TokenStringReplacer();
    virtual void UpdateValue();
};
}

namespace GUI {
class ScaleformTokenObserver : public SmartData::TokenStringReplacer {
public:
    virtual ~ScaleformTokenObserver();
    virtual void OnTokenChanged();
    char pad44[0x1C];
    void* movie;
    std::wstring label;
    unsigned int id;
    void Rebind(const std::wstring& label);
};
}

// FUNCTION: 0x00524B80
void GUI::ScaleformTokenObserver::Rebind(const std::wstring& label)
{
    SmartData::TokenStringObserver::Refresh();
    this->label = label;
}
