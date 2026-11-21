#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
namespace Messages {
void Send(void* a, void* b);
}

namespace Messages {

}

namespace SmartData {
class TokenStringObserver : public Messages::Observer {
public:
    virtual void OnNotified(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~TokenStringObserver();
    virtual void UpdateValue();
    int text[7];
    bool resolved;
    bool dirty;
    bool singlePath;
    void* finalAttribute;
    int unk38;
    float delay;
    float elapsed;
};

class TokenStringNotifier : public TokenStringObserver {
public:
    virtual ~TokenStringNotifier();
    virtual void Notify();
    void* unk44;
    void* unk48;
};
}

// FUNCTION: 0x005C75A0
void SmartData::TokenStringNotifier::Notify()
{
    Messages::Send(unk44, unk48);
}
