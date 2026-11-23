#pragma once
// RunCurrentCommand still renames the pool's former local SubAction declaration.
#pragma push_macro("SubAction")
#undef SubAction
#include "SubAction.h"
#include <windows.h>
#include <new>
#include <Multithreading/Mutex.h>
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace GUI { class StatsFloaty; }
namespace ECBase {
template<class T> class ECDynArray {
public:
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int n) { if (!(n < size())) _invalid_parameter_noinfo(); return first[n]; }
    void* GetAt(unsigned int index) { if (index < size()) return &(*this)[index]; return &s_default; }
    int unk0; T* first; T* last; T* end;
    static T s_default;
};
template<> class ECDynArray<GUI::StatsFloaty*> {
public:
    static GUI::StatsFloaty* s_default;
    GUI::StatsFloaty** first; GUI::StatsFloaty** last; GUI::StatsFloaty** end;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
};
}
namespace std {
template<class T> class vector : public ECBase::ECDynArray<T> {
public:
    explicit vector(unsigned int count);
    ~vector() { ((vector<void*>*)this)->_Tidy(); }
    void _Tidy() throw();
    void resize(unsigned int n);
    void push_back(const T& value);
    unsigned int inl_size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& At(unsigned int i) { if (i < inl_size()) return (*this)[i]; return *(T*)&ECBase::ECDynArray<void*>::s_default; }
};
template<> class vector<unsigned int> { public: unsigned int size(); };
}
class SubActionPool {
public:
    void Release(unsigned int* record);
    SubActionPool(unsigned int count);
    ~SubActionPool();
    unsigned char Grow(unsigned int count);
    void* AllocateSubAction();
    void* New();
    void ReleaseAll();
    std::vector<void*> blocks;
    std::vector<SubAction*> records;
    unsigned int usedCount;
    Multithreading::Mutex mutex;
};
#pragma pop_macro("SubAction")
