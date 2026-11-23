#pragma once

#ifdef DAO_USE_MESSAGE_OBSERVER_BASE
#include "Messages/MessageObserver.h"
#else
#include "Messages/Observer.h"
#endif

namespace SmartData {
class Pending;

class TokenStringObserver : public Messages::Observer {
public:
    TokenStringObserver(void* path, float delay);
    TokenStringObserver(const TokenStringObserver& other);
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~TokenStringObserver();
    void Refresh();
    virtual void Notify();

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
    TokenStringNotifier(void* path, void* arg2, void* arg3);
    TokenStringNotifier(const TokenStringNotifier& other) : TokenStringObserver(other) {
        unk44 = other.unk44;
        unk48 = other.unk48;
    }
    virtual ~TokenStringNotifier();
    virtual void Notify();

    Pending* unk44;
    void* unk48;
};
}
