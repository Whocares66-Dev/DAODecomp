namespace std {
class wstring {
public:
    int pad0[7];
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace SmartData {
class TokenManager {
public:
    static TokenManager* Get();
    std::wstring ReplaceTokens(const std::wstring& text, void* outTokenPaths);
};

class TokenStringReplacer {
public:
    virtual void OnNotified(void* attribute);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~TokenStringReplacer();
    virtual void UpdateValue();
    virtual void OnTokenChanged(void* a);

    int pad4[4];
    std::wstring text14;
    unsigned short unk30;
    unsigned char unk32;
    unsigned char pad33;
    int pad34[4];
    std::wstring text44;

    void RefreshEmbeddedText(void* paths);
};
}

// FUNCTION: 0x005C7FC0
void SmartData::TokenStringReplacer::RefreshEmbeddedText(void* paths)
{
    text44 = SmartData::TokenManager::Get()->ReplaceTokens(text14, paths);
    OnTokenChanged(&text44);
}
