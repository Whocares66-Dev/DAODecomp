#pragma once
#include <intrin.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Multithreading {
class Mutex { public: Mutex(bool recursive = false, int unused = 0); ~Mutex(); int pad[8]; };
}
namespace std {
template<class T> class vector {
public:
    vector(unsigned int n = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int n) { if (!(n < size())) _invalid_parameter_noinfo(); return first[n]; }
    T* At(unsigned int n) { if (n < size()) return &(*this)[n]; return &s_default; }
    void push_back(const T& value);
    void resize(unsigned int newSize);
    int pad0;
    T* first;
    T* last;
    T* end;
    static T s_default;
};
template<> unsigned int vector<void*>::size() const;
}
namespace ECResMan {
class ReadRequestTask { public: ReadRequestTask(); };
class TaskPool {
public:
    void Release(unsigned int* taskRef);
    void ReleaseAll();
    ~TaskPool();
    TaskPool(unsigned int initialCount);
    bool Grow(unsigned int count);
    void* Acquire();
    ReadRequestTask* NewReadRequestTask();
    std::vector<void*> unk00;
    std::vector<unsigned int> unk10;
    unsigned int unk20;
    Multithreading::Mutex mutex24;
};
}

