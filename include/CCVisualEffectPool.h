#pragma once
#include <windows.h>
#include <new>
extern "C" void __cdecl _invalid_parameter_noinfo();
class CCVisualEffect {
public:
    CCVisualEffect(int flags);
    virtual ~CCVisualEffect();
    char pad[0x45c];
};
namespace Core {
class Core { public: template<class T> int VectorIndexOf(T* value); };
}
namespace ECBase { template<class T> struct ECDynArray; }
namespace std {
template<class T> struct vector : Core::Core {
    int unk0; T* first; T* last; T* end;
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void push_back(const T& value);
    void resize(unsigned int n);
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    unsigned int inl_size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& operator[](unsigned int i) {
        if (!(i < inl_size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& At(unsigned int i);
};
}
namespace ECBase {
template<class T> struct ECDynArray : Core::Core {
    int unk0; T* first; T* last; T* end;
    static T s_default;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int i) { if (!(i < this->size())) _invalid_parameter_noinfo(); return this->first[i]; }
    T& Get(unsigned int i) { if (i < this->size()) return (*this)[i]; return s_default; }
    T* At(unsigned int i) { if (i < this->size()) return &(*this)[i]; return &s_default; }
};
}
namespace std {
template<class T> __forceinline T& vector<T>::At(unsigned int i) {
    if (i < inl_size()) return (*this)[i];
    return *(T*)&ECBase::ECDynArray<void*>::s_default;
}
template<> unsigned int vector<void*>::size() const;
}
namespace std {
template<> struct vector<CCVisualEffect*> : ECBase::ECDynArray<CCVisualEffect*> {
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void resize(unsigned int n);
};
}namespace Multithreading {
class Mutex { public: int pad[8]; Mutex(bool recursive = false, int unused = 0); ~Mutex(); };
}
class CCVisualEffectPool {
public:
    void Release(void* effectSlot);
    ~CCVisualEffectPool();
    void ReleaseAll();
    bool Grow(unsigned int n);
    CCVisualEffect* Acquire();
    CCVisualEffectPool(unsigned int n);
    CCVisualEffect* NewEffect();
    std::vector<void*> blocks;
    std::vector<CCVisualEffect*> slots;
    unsigned int inUse;
    Multithreading::Mutex mutex;
};


