#pragma once
#include "Multithreading/Mutex.h"
#include <Multithreading/ScopedLock.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
extern int DAT_00C4BF28;
namespace ECBase {
template<class T> class ECDynArray {
public:
 static T s_default;
 T* first; T* last; T* end;
 unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
};
}
namespace std {
template<class T> class vector {
public:
 vector(unsigned int count);
 void _Tidy() throw();
 ~vector() { _Tidy(); }
 void push_back(void* const& v);
 void resize(unsigned int n);
 unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
 unsigned int VectorIndexOf(T* value);
 unsigned int inl_size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
 T& operator[](unsigned int i) { if (!(i < inl_size())) _invalid_parameter_noinfo(); return first[i]; }
 T& Peek(unsigned int i) { if (i < size()) return (*this)[i]; return s_default; }
 T& At(unsigned int i) { if (i < inl_size()) return (*this)[i]; return *(T*)&ECBase::ECDynArray<void*>::s_default; }
 T* GetAt(unsigned int i) { if (i < size()) { if (!(i < size())) _invalid_parameter_noinfo(); return first + i; } return (T*)&DAT_00C4BF28; }
 void** at(unsigned int i);
 int pad0; T* first; T* last; T* end;
 static T s_default;
};
template<> unsigned int vector<unsigned int>::size() const;
}
class PooledListNodePool {
public:
 void FreeNode(void** node);
 ~PooledListNodePool();
 void FreeAll();
 void* AllocateSlot();
 void* AllocateNode();
 bool Grow(unsigned int nodeCount);
 PooledListNodePool(unsigned int initialNodes);
 std::vector<unsigned int> nodes;
 std::vector<void*> freeList;
 unsigned int unk20;
 Multithreading::Mutex lock;
};

