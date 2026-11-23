#define wstring ObserverSDKWString
#include <vector>
#undef wstring
#include "Messages/Private/ObserverArray.h"
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring {
    int pad[7];
    ~wstring() throw();
};
}

extern unsigned char DAT_00bf9b51;

namespace SmartData {
class TokenStringObserver : public Messages::Observer {
public:
    static Core::VectorOps<void*> s_all;
    virtual void UpdateValue();
    virtual void OnNotify(void* attribute);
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
    s_all.VectorRemoveValue(b);
    DAT_00bf9b51 = 1;
    ((std::wstring*)text)->~wstring();
}
