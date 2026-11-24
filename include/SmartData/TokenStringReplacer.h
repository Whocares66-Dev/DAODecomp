#pragma once

#include "ECBase/ECString.h"
#include "SmartData/IAttribute.h"
#include "SmartData/TokenPath.h"
#include "Messages/Observer.h"

namespace SmartData {
class TokenStringObserver : public Messages::Observer {
public:
    TokenStringObserver(void* path, float delay);
    virtual void OnNotify(void* attribute);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~TokenStringObserver();
    virtual void UpdateValue();
    void Refresh();
    void Resolve(Messages::Observable* skipOwner);
    static bool s_updateEnabled;
    ECBase::ECString text;
    bool resolved;
    bool dirty;
    bool singlePath;
    unsigned char pad33;
    IAttribute* finalAttribute;
    int unk38;
    float delay;
    float elapsed;
};
class TokenStringReplacer : public TokenStringObserver {
public:
    TokenStringReplacer(void* path, float period);
    virtual ~TokenStringReplacer();
    virtual void UpdateValue();
    virtual void OnTokenChanged(void* value) {}
    void RefreshText();
    void RefreshEmbeddedText(std::vector<TokenPath>* paths);
    ECBase::ECString text44;
};
}
