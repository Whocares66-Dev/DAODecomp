#pragma once

// TokenPath declares the game ABI for the out-of-line wide-string operations.
#define wstring VC8WString
#include "ECBase/ECString.h"
#include "SmartData/IAttribute.h"

#undef wstring
#include "SmartData/TokenPath.h"

// Observer uses a separate container declaration for its private array.
#define std ObserverContainers
#include "Messages/Observer.h"
#undef std
namespace SmartData {
class TokenStringObserver : public Messages::Observer {
public:
    TokenStringObserver(void* path, float delay);
    virtual void OnNotify(void* attribute);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~TokenStringObserver();
    virtual void UpdateValue();
    std::wstring text;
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


