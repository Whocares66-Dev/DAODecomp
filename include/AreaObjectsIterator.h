#pragma once

#include <TargetIterator.h>

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
// VC8 <vector>: AreaObjectsIterator::pad_0000 is at +0xC, expected +0x0. Keep the matched layout.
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
}

class CCObject;

class CCArea {
public:
    char pad0[0x690];
    ECBase::ECDynArray<unsigned int> objectIds;
};

class CCObject {
public:
    CCArea* Area();
};

class AreaObjectsIterator : public TargetIterator {
public:
    AreaObjectsIterator(unsigned int referenceId, void* filter);
    virtual ~AreaObjectsIterator();
    virtual bool IsCandidate(CCObject* object);
    virtual void CollectCandidates(void* outObjects);
    static bool __cdecl LessByScreenX(void* a, void* b);
    bool (*filter)(void*);
};

