#pragma once
#pragma push_macro("GetClassInfo")
#pragma push_macro("RegisterClass")
#include "Multithreading/Mutex.h"
#pragma pop_macro("RegisterClass")
#pragma pop_macro("GetClassInfo")
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include <new>
extern "C" void __cdecl _invalid_parameter_noinfo();
class Alert { public: Alert(); virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(int); };
namespace GUI { class MessageFloaty; class StatsFloaty; }
namespace ECBase {
template<class T> class ECDynArray {
public:
 T* first; T* last; T* end; static T s_default;
 T* At(unsigned int index);
 unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
 T& operator[](unsigned int n) { if (!(n < size())) _invalid_parameter_noinfo(); return *(first + n); }
 T& Get(unsigned int i) { if (i < size()) return (*this)[i]; return s_default; }
 __forceinline void AtOffset(unsigned int idx, const volatile unsigned int& off, T*& result) { if (idx < size()) { result = first; _ReadWriteBarrier(); result = (T*)((char*)result + off); } else result = &s_default; }
};
template<> class ECDynArray<Alert*> {
public:
 int unk0; Alert** first; Alert** last; static Alert* s_default;
 Alert** At(unsigned int index);
 unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
 Alert*& operator[](unsigned int n) { if (!(n < size())) _invalid_parameter_noinfo(); return *(first + n); }
 Alert*& Get(unsigned int i) { if (i < size()) return (*this)[i]; return s_default; }
};
}
namespace std {
template<class T> struct vector {
 int unk0;
 union { struct { T* first; T* last; int unkC; }; ECBase::ECDynArray<GUI::MessageFloaty*> items; };
 vector(unsigned int count); ~vector() { _Tidy(); }
 unsigned int size(); void _Tidy() throw(); void push_back(const T&); void resize(unsigned int);
 unsigned int inl_size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
 __forceinline T& operator[](unsigned int i) { if (!(i < inl_size())) _invalid_parameter_noinfo(); return first[i]; }
 __forceinline T& At(unsigned int i) { if (i < inl_size()) return (*this)[i]; return *(T*)&ECBase::ECDynArray<void*>::s_default; }
};
}
class AlertPool {
public:
 std::vector<Alert*> items; std::vector<Alert*> freeList; unsigned int count; Multithreading::Mutex mutex;
 void Release(void**); ~AlertPool(); void ReleaseAll(); bool Grow(unsigned int); Alert* Acquire(); AlertPool(unsigned int); Alert* NewAlert();
};
