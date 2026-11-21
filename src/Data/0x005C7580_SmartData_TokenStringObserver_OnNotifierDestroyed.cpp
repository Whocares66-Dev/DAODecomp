#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
namespace Messages {

}

extern unsigned char DAT_00bf9b51;

namespace SmartData {
class TokenStringObserver : public Messages::Observer {
public:
    virtual void UpdateValue();
    virtual void OnNotified(void* attribute);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~TokenStringObserver();
    int pad14[0x30 / 4 - 5];
    bool resolved;
    bool dirty;
};
}

// FUNCTION: 0x005C7580
void SmartData::TokenStringObserver::OnNotifierDestroyed(void* attribute) {
    StopObservingAll();
    resolved = false;
    dirty = true;
    DAT_00bf9b51 = 1;
}
