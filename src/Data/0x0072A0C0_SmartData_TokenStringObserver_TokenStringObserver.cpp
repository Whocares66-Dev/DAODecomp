namespace std
{
template <class T> struct vector
{
    vector(const vector &other);
    int pad[4];
};
struct wstring
{
    int pad[7];
    wstring(const wstring &other);
    ~wstring();
};
} // namespace std

namespace Messages
{
class Observer
{
  public:
    Observer(const Observer &other) : observed(other.observed)
    {
    }
    virtual void OnNotify(void *message) = 0;
    virtual void OnNotifierDestroyed(void *attribute);
    virtual ~Observer();
    std::vector<unsigned int> observed;
};
} // namespace Messages

namespace SmartData
{
class TokenStringObserver : public Messages::Observer
{
  public:
    TokenStringObserver(const TokenStringObserver &other);
    virtual void UpdateValue();
    virtual void OnNotify(void *attribute);
    virtual void OnNotifierDestroyed(void *attribute);
    virtual ~TokenStringObserver();
    std::wstring text;
    bool resolved;
    bool dirty;
    bool singlePath;
    void *finalAttribute;
    int unk38;
    float delay;
    float elapsed;
};
} // namespace SmartData

// FUNCTION: 0x0072A0C0
SmartData::TokenStringObserver::TokenStringObserver(const TokenStringObserver &other)
    : Messages::Observer(other), text(other.text)
{
    resolved = other.resolved;
    dirty = other.dirty;
    singlePath = other.singlePath;
    finalAttribute = other.finalAttribute;
    unk38 = other.unk38;
    delay = other.delay;
    elapsed = other.elapsed;
}
