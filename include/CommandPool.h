#pragma once
#include "Multithreading/Mutex.h"
#include <Multithreading/ScopedLock.h>
#include <new>
extern "C" void __cdecl _invalid_parameter_noinfo();
struct Command {
    unsigned short sequence;
    char pad[18];
    Command();
    void FreeData();
    __declspec(noinline) void SetSequence(unsigned short s);
};
namespace std {
template<class T> struct vector {
    int pad0;
    T* first;
    T* last;
    T* end;
    vector(unsigned int count);
    unsigned int size();
    void push_back(const T& value);
    void resize(unsigned int size);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}
namespace ECBase {
template<class T> struct ECDynArray : std::vector<void*> {
    ECDynArray(unsigned int count) : std::vector<void*>(count) {}
    static T s_default;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)((reinterpret_cast<int>(last) - reinterpret_cast<int>(first)) >> 2); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(T*)(reinterpret_cast<int>(first) + n * 4);
    }
    void* At(unsigned int index) {
        if (index < size()) return &(*this)[index];
        return &s_default;
    }
    __forceinline T* GetAt(unsigned int index) {
        if (index < static_cast<unsigned int>(size())) {
            if (!(index < static_cast<unsigned int>(size()))) _invalid_parameter_noinfo();
            return reinterpret_cast<T*>(reinterpret_cast<unsigned int>(first) + index * sizeof(T));
        }
        return &s_default;
    }
};
}
class CommandPool {
public:
    void Release(unsigned int* param_1);
    void Release(void* command);
    static void __stdcall ReleaseCommand(void* command);
    bool AddBlock(unsigned int count);
    void* TakeFreeCommand();
    void* AllocateCommand();
    void ReleaseQueue(void* listQueue);
    void ReleaseAll();
    ~CommandPool();
    CommandPool(unsigned int initialBlocks);
    Command* New();
    std::vector<void*> blocks;
    std::vector<void*> records;
    unsigned int usedCount;
    Multithreading::Mutex mutex;
};



