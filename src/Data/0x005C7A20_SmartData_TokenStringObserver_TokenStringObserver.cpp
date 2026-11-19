namespace std {
template <class T> struct vector {
    void push_back(const T& v);
};
struct wstring {
    int pad[7];
    wstring();
    wstring(const wstring& other);
    ~wstring();
};
}

extern unsigned char DAT_00bf9b51;

namespace Messages {
class Observer {
public:
    virtual void OnNotified(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    Observer();
    int observed[4];
};
}

namespace SmartData {
class TokenStringObserver : public Messages::Observer {
public:
    TokenStringObserver(void* path, float delayTime);
    virtual void OnNotified(void* attribute);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~TokenStringObserver();
    virtual void UpdateValue();
    static std::vector<unsigned int> s_all;
    std::wstring text;
    bool resolved;
    bool dirty;
    bool singlePath;
    void* finalAttribute;
    int unk38;
    float delay;
    float elapsed;
};
}

// FUNCTION: 0x005C7A20
SmartData::TokenStringObserver::TokenStringObserver(void* path, float delayTime)
    : Messages::Observer(), text(*(const std::wstring*)path)
{
    delay = delayTime;
    elapsed = 0.0f;
    resolved = false;
    dirty = false;
    finalAttribute = 0;
    unk38 = -1;
    singlePath = true;
    path = this;
    s_all.push_back((unsigned int&)path);
    DAT_00bf9b51 = 1;
}
