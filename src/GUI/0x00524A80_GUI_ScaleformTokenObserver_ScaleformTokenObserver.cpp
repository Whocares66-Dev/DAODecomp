namespace std {
class wstring {
public:
    int unk0[7];
    wstring();
    wstring(const wstring& other);
    ~wstring();
};
}

class GuiMovie;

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
    TokenStringReplacer(void* path, float period);
    virtual void OnTokenChanged(void* a);
    virtual ~TokenStringReplacer();
    virtual void UpdateValue();
};
}

namespace GUI {
class ScaleformTokenObserver : public SmartData::TokenStringReplacer {
public:
    ScaleformTokenObserver(GuiMovie* movie, std::wstring* label, unsigned int id, std::wstring* tokenPath, std::wstring* extra, float delay);
    virtual ~ScaleformTokenObserver();
    virtual void OnTokenChanged(void* value);
    char pad44[0x1C];
    GuiMovie* movie;
    std::wstring label;
    std::wstring other80;
    unsigned int id;
};
}

// FUNCTION: 0x00524A80
GUI::ScaleformTokenObserver::ScaleformTokenObserver(GuiMovie* movieArg, std::wstring* labelArg, unsigned int idArg, std::wstring* tokenPath, std::wstring* extra, float delay)
    : SmartData::TokenStringReplacer(tokenPath, delay), movie(movieArg), label(*extra), other80(*labelArg), id(idArg)
{
}
