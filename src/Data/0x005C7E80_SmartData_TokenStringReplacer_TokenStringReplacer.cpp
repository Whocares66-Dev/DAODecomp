namespace std {
class wstring {
public:
    int pad0[7];
    wstring();
    ~wstring();
};
}

namespace SmartData {
class TokenStringObserver {
public:
    TokenStringObserver(void* path, float delay);
    virtual void OnNotify(void* attribute);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~TokenStringObserver();
    virtual void UpdateValue();
    int pad4[16];
};

class TokenStringReplacer : public SmartData::TokenStringObserver {
public:
    TokenStringReplacer(void* path, float period);
    std::wstring text44;
    virtual void OnTokenChanged(void* a);
    virtual ~TokenStringReplacer();
    virtual void UpdateValue();
};
}

// FUNCTION: 0x005C7E80
SmartData::TokenStringReplacer::TokenStringReplacer(void* path, float period)
    : TokenStringObserver(path, period)
{
}
