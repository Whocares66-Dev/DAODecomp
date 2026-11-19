namespace std {
struct wstring {
    int pad[7];
    ~wstring() throw();
};
}

namespace Core {
struct VectorOps {
    void VectorRemoveValue(void** value);
};
}

namespace Messages {
class Observer {
public:
    virtual void OnNotified(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    void StopObservingAll();
    int observedPad[4];
};
}

extern unsigned char DAT_00bf9b51;

namespace SmartData {
class TokenStringObserver : public Messages::Observer {
public:
    static Core::VectorOps s_all;
    virtual void UpdateValue();
    virtual void OnNotified(void* attribute);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~TokenStringObserver();
    int text[7];
    bool resolved;
    bool dirty;
    bool singlePath;
    void* finalAttribute;
    float delay;
    float elapsed;
};
}

// FUNCTION: 0x005C7660
SmartData::TokenStringObserver::~TokenStringObserver()
{
    void* b = this;
    s_all.VectorRemoveValue(&b);
    DAT_00bf9b51 = 1;
    ((std::wstring*)text)->~wstring();
}
