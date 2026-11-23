#define wstring ObserverSDKWString
#include <vector>
#undef wstring
#include "Messages/Private/ObserverArray.h"
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wstring& other);
    ~wstring();
};
}

extern unsigned char DAT_00bf9b51;

namespace SmartData {
class TokenStringObserver : public Messages::Observer {
public:
    TokenStringObserver(void* path, float delayTime);
    virtual void UpdateValue();
    virtual void OnNotify(void* attribute);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~TokenStringObserver();
    static Core::VectorOps<void*> s_all;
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
    s_all.push_back(&path);
    DAT_00bf9b51 = 1;
}
