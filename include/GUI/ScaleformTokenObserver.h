#pragma once
#include "ECBase/ECString.h"

#include "Messages/Observer.h"

#include "Map.h"

// out of line in the exe: the id map's tree operator[] (0x0051FD90; AddTokenObserver 0x0051A3C0, AddTokenObserverWithID
// 0x0051A4A0)
template<> void*& std::map<unsigned int, void*>::operator[](const unsigned int& key);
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
    Map<unsigned int, void*> observersById;  // +0x84 (FindValue 0x0051F4F0 on +0x84)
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
