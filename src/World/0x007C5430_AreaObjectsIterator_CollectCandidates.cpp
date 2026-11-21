extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;

    bool empty() const;
    unsigned size() const;
    void push_back(const T&);

    __forceinline unsigned Count() const {
        return first == 0 ? 0 : static_cast<unsigned>(last - first);
    }

    __forceinline T& operator[](unsigned i) {
        if (!(i < Count())) _invalid_parameter_noinfo();
        return *(first + i);
    }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;

    __forceinline T& operator[](unsigned i) {
        if (i < this->Count()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
template<class T> T ECDynArray<T>::s_default;
}

class CCObject;
class CCCreature;

class CClientExoApp {
public:
    CCCreature* GetControlledCreature();
    CCObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCArea {
public:
    char pad0[0x690];
    ECBase::ECDynArray<unsigned int> objectIds;
};

class CCObject {
public:
    CCArea* Area();
};

class CCCreature : public CCObject {};

#include "TargetIterator.h"

class AreaObjectsIterator : public TargetIterator {
public:
    virtual ~AreaObjectsIterator();
    virtual bool IsCandidate(CCObject* object);
    virtual void CollectCandidates(void* outObjects);
    void* filter;
};

// FUNCTION: 0x007C5430
void AreaObjectsIterator::CollectCandidates(void* outObjects)
{
    CCCreature* creature = g_clientExoApp->GetControlledCreature();
    if (creature == 0) return;
    CCArea* area = creature->Area();
    if (area == 0) return;
    ECBase::ECDynArray<unsigned int>* ids = &area->objectIds;
    if (ids->empty()) return;
    unsigned int i = 0;
    if (i < ids->size()) {
        std::vector<CCObject*>* dst = static_cast<std::vector<CCObject*>*>(outObjects);
        do {
            CCObject* object = g_clientExoApp->GetObjectById((*ids)[i]);
            if (object != 0 && IsCandidate(object)) {
                dst->push_back(object);
            }
            ++i;
        } while (i < ids->size());
    }
}
