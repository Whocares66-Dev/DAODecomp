#pragma once
#include "ECBase/ECString.h"

#include "Messages/Observer.h"

namespace std {
template<class K, class V> class map {
public:
    V& operator[](const K* key);
};
}
namespace stdext {
template<class K, class V> class hash_map {
public:
    V& operator[](const K* key);
};
}

class GuiMovie {
public:
    char pad0[0x3c];
    stdext::hash_map<ECBase::ECString, void*> objects;
    char pad1[0x84 - 0x3c - sizeof(stdext::hash_map<ECBase::ECString, void*>)];
    std::map<unsigned int, void*> observersById;
    char pad2[0x98 - 0x84 - sizeof(std::map<unsigned int, void*>)];
    unsigned int nextObserverId;
    void QueueTokenValue(unsigned int id, void* value);
    bool HasTokenObserver(ECBase::ECString* label);
    bool HasTokenObserverWithID(unsigned int id);
    unsigned int AddTokenObserverWithID(unsigned int id, ECBase::ECString* tokenPath, float delay);
    unsigned int AddTokenObserver(ECBase::ECString* label, ECBase::ECString* tokenPath, ECBase::ECString* extra);
};

namespace SmartData {
class TokenStringObserver : public Messages::Observer {
public:
    virtual void OnNotify(void* attribute);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~TokenStringObserver();
    virtual void UpdateValue();
    void Refresh();
    ECBase::ECString text;
    char pad30[0x0C];
    float delay;
    float elapsed;
};

class TokenStringReplacer : public TokenStringObserver {
public:
    TokenStringReplacer(void* path, float period);
    virtual ~TokenStringReplacer();
    virtual void UpdateValue();
    virtual void OnTokenChanged(void* value);
};
}

namespace GUI {
class ScaleformTokenObserver : public SmartData::TokenStringReplacer {
public:
    ScaleformTokenObserver(GuiMovie* movie, ECBase::ECString* label, unsigned int id, ECBase::ECString* tokenPath, ECBase::ECString* extra, float delay);
    virtual ~ScaleformTokenObserver();
    virtual void OnTokenChanged(void* value);
    void Rebind(const ECBase::ECString& label);

    char pad44[0x1C];
    GuiMovie* movie;
    ECBase::ECString label;
    ECBase::ECString other80;
    unsigned int id;
};
}
