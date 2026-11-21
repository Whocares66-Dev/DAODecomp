void __cdecl _invalid_parameter_noinfo();
namespace Multithreading { class Thread; class Event { public: bool Set(); }; class Semaphore { public: bool Release(long); }; class Thread { public: char pad0[0x20]; Semaphore sem; }; }
namespace ECBase {
template<class T> class ECDynArray;
template<class T> struct CheckedDynIter {
 const ECDynArray<T>* _Mycont; T* _Myptr;
 __forceinline CheckedDynIter(T* p, const ECDynArray<T>* c) { if (!(c && c->first <= p && p <= c->last)) _invalid_parameter_noinfo(); _Mycont=c; _Myptr=p; }
 __forceinline CheckedDynIter operator-(int off) const { CheckedDynIter tmp=*this; if (!tmp._Mycont) _invalid_parameter_noinfo(); if (!(tmp._Myptr-off <= tmp._Mycont->last && tmp._Myptr-off >= tmp._Mycont->first)) _invalid_parameter_noinfo(); tmp._Myptr-=off; return tmp; }
 __forceinline T& operator*() const { if (!_Mycont) _invalid_parameter_noinfo(); if (!(_Myptr < _Mycont->last)) _invalid_parameter_noinfo(); return *_Myptr; }
};
template<class T> class ECDynArray { public: int unk0; T* first; T* last;
 __forceinline unsigned size() const { unsigned count = 0; if (first) count = (unsigned)(last-first); return count; }
 __forceinline T* Begin() { if (size() != 0) { CheckedDynIter<T> it(first,this); return &*it; } return 0; }
 __forceinline T* End() { if (size() != 0) { CheckedDynIter<T> it(last,this); return &*(it-1)+1; } return 0; }
}; }
namespace Multithreading { class ThreadManager { public: virtual ~ThreadManager(); char pad0[0x4c]; ECBase::ECDynArray<Thread*> list; char pad1[4]; Event event; void RequestShutdown(); }; }
// FUNCTION: 0x004BC3A0
void Multithreading::ThreadManager::RequestShutdown() { event.Set(); Thread** cur=list.Begin(); while (cur != list.End()) { (*cur)->sem.Release(1); ++cur; } }



