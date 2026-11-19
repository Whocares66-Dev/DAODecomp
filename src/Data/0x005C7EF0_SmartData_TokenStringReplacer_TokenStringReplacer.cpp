namespace std {
class wstring {
public:
    int pad0[7];
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace SmartData {
class TokenStringObserver {
public:
    virtual void OnNotify(void* attribute);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~TokenStringObserver();
    virtual void UpdateValue();

    int pad4[4];
    std::wstring text14;
    unsigned short unk30;
    unsigned char unk32;
    unsigned char pad33;
    int pad34[4];
};

class TokenStringReplacer : public TokenStringObserver {
public:
    virtual void OnTokenChanged(void* a);
    virtual ~TokenStringReplacer();
    virtual void UpdateValue();

    std::wstring text44;
};
}

// FUNCTION: 0x005C7EF0
SmartData::TokenStringReplacer::~TokenStringReplacer()
{
}
