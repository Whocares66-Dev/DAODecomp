#pragma once
#include <windows.h>
#include <new>
#include "Multithreading/ScopedLock.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Renderer { class LightState { public: int pad[0x220/4]; LightState(); ~LightState(); }; }
namespace ECBase { template<class T> class ECDynArray; }
namespace std {
template<class T> struct vector {
    int unk0; T* first; T* last; T* end;
    vector(unsigned int count = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void push_back(const T& value);
    void resize(unsigned int n);
    unsigned int size() const;
    unsigned int inl_size() const { return first == 0 ? 0 : (unsigned int)(last-first); }
    T& operator[](unsigned int i) { if (!(i < inl_size())) _invalid_parameter_noinfo(); return first[i]; }
    T& At(unsigned int i) { if (i < inl_size()) return (*this)[i]; return *(T*)&ECBase::ECDynArray<void*>::s_default; }
    T& Get(unsigned int i) { if (i < inl_size()) return (*this)[i]; return *(T*)&ECBase::ECDynArray<Renderer::LightState*>::s_default; }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int n = 0) : std::vector<T>(n) {}
    static T s_default;
    __forceinline unsigned int size() const { return this->first == 0 ? 0 : (unsigned int)(this->last-this->first); }
    T* At(unsigned int i) { if (i < this->size()) return &(*this)[i]; return &s_default; }
    T& Get(unsigned int i) { if (i < this->size()) return (*this)[i]; return s_default; }
};
}
namespace Renderer {
class LightStatePool {
public:
    std::vector<void*> items;
    std::vector<unsigned int> freeList;
    union { unsigned int count; unsigned int unk20; };
    Multithreading::Mutex mutex;
    LightStatePool(unsigned int count);
    ~LightStatePool();
    void Release(void* item);
    void ReleaseAll();
    bool Grow(unsigned int n);
    void* Acquire();
    LightState* AcquireConstructed();
};
}



