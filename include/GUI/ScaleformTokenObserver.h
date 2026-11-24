#pragma once
#include "ECBase/ECString.h"

#include "SmartData/TokenStringReplacer.h"

#include "Map.h"

// out of line in the exe: the id map's tree operator[] (0x0051FD90; AddTokenObserver 0x0051A3C0, AddTokenObserverWithID
// 0x0051A4A0)
template<> void*& std::map<unsigned int, void*>::operator[](const unsigned int& key);
#include <hash_map>
template<> void*& stdext::hash_map<ECBase::ECString, void*>::operator[](const ECBase::ECString& key);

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

namespace GUI {
class ScaleformTokenObserver : public SmartData::TokenStringReplacer {
public:
    ScaleformTokenObserver(GuiMovie* movie, ECBase::ECString* label, unsigned int id, ECBase::ECString* tokenPath, ECBase::ECString* extra, float delay);
    virtual ~ScaleformTokenObserver();
    virtual void OnTokenChanged(void* value);
    void Rebind(const ECBase::ECString& label);

    GuiMovie* movie;
    ECBase::ECString label;
    ECBase::ECString other80;
    unsigned int id;
};
}
