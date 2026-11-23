#pragma once
#include "Multithreading/Mutex.h"
#include <Multithreading/ScopedLock.h>
#include <new>
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> struct vector;
template<> struct vector<void*> {
    int pad0;
    void** first;
    void** last;
    void** end;
    vector(unsigned int count);
    unsigned int size();
    void push_back(void* const& value);
    void resize(unsigned int size);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
template<> struct vector<unsigned int> {
    int pad0;
    unsigned int* first;
    unsigned int* last;
    unsigned int* end;
    vector(unsigned int count);
    unsigned int size();
    void push_back(const unsigned int& value);
    void resize(unsigned int size);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}
#if defined(Command) || defined(vector)
// Legacy includers isolate their layout declarations with these aliases.
// Leave the complete Command declaration to their own include of Command.h.
#if defined(Command) && defined(SetSequence)
#pragma pop_macro("Command")
#endif
class Command;
#else
#pragma push_macro("small")
#undef small
// Some pool users supply their own data-array and 2DA interfaces.
#define CDataArrays CommandHeaderDataArrays
#define C2DASource CommandHeader2DASource
#include "Command.h"
#undef C2DASource
#undef CDataArrays
#pragma pop_macro("small")
#endif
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



