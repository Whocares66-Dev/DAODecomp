#pragma once
#include <windows.h>
#include <Multithreading/Mutex.h>
namespace std { class wstring { public: int pad[7]; wstring(const wchar_t*); wstring(const wstring&); ~wstring(); }; }
#undef Yield
void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector { public:
 void* first; void* last; void* end;
 vector(unsigned int); void _Tidy() throw(); ~vector(){_Tidy();}
 __declspec(noalias) void push_back(void* const&);
};
template<class T> struct greater {};
template<class T> struct deque { void push_back(const T&); };
template<class K,class V,class C> struct map { V* operator[](const K&); };
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<void*> { public:
 char pad0[4];
 ECDynArray(unsigned int n=0):std::vector<void*>(n) {}
 void DeleteAllVirtual(unsigned char);
 __declspec(noalias) void push_back(const T&);
 T* Back();
 unsigned size() const { T* f=(T*)this->last; T* l=(T*)this->std::vector<void*>::end; return f ? l-f : 0; }
 class iterator { public: ECDynArray* cont; T* ptr;
 iterator(T* p,ECDynArray* v) { if (!(v==0 || ((T*)v->last<=p && p<=(T*)v->std::vector<void*>::end))) _invalid_parameter_noinfo(); cont=v; ptr=p; }
 T& operator*() const { if (!cont) _invalid_parameter_noinfo(); if (!(ptr<(T*)cont->std::vector<void*>::end)) _invalid_parameter_noinfo(); return *ptr; }
 iterator& operator+=(int off) { if (!cont) _invalid_parameter_noinfo(); if (!(ptr+off<=(T*)cont->std::vector<void*>::end && ptr+off>=(T*)cont->last)) _invalid_parameter_noinfo(); ptr+=off; return *this; }
 iterator operator-(int off) const { iterator tmp=*this; return tmp+=-off; }
 };
 T* Begin() { return size()? &*iterator((T*)this->last,this):0; }
 T* End() { return size()? &*(iterator((T*)this->std::vector<void*>::end,this)-1)+1:0; }
 T* begin() { return Begin(); } T* end() { return End(); }
 T& operator[](unsigned i) { if(i<size()) { if(i>=size()) _invalid_parameter_noinfo(); return ((T*)this->last)[i]; } return s_default; }
 static T s_default;
};
}
namespace Multithreading {
class Thread { public: char pad[0x52]; bool unk52; bool unk53; bool unk54; char pad55[3]; Thread(unsigned int,const std::wstring&,bool,int,bool); bool Resume(); bool WaitForExit(); };
class Semaphore { public: int unk0; bool Wait(unsigned int); bool Release(long); };
class Event { public: Event(unsigned char,unsigned char); ~Event(); bool Reset(); bool Wait(unsigned int); bool Set(); char pad0[4]; union { unsigned char flag64; bool unk4; }; union { unsigned char flag65; bool unk5; }; char pad1[10]; };
class Task { public: virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual int GetCount(); int unk4; Task* unk8; union { unsigned int index; int priority; }; };
class TaskPriorityMap { public: bool IsEmpty(); Task* PopFront(); bool Remove(Task*&); Task*& Front(); std::deque<Task*>* operator[](const unsigned int&); };
class QueueSlot { public: Mutex mutex; Semaphore sem; union { TaskPriorityMap map; TaskPriorityMap queues; }; };
class TaskQueueVector : public std::vector<void*> { public:
 TaskQueueVector(unsigned int n):std::vector<void*>(n) {} void DeleteAll(bool); char pad0[0x30];
 QueueSlot** Begin() { return ((ECBase::ECDynArray<QueueSlot*>*)this)->Begin(); }
 QueueSlot** End() { return ((ECBase::ECDynArray<QueueSlot*>*)this)->End(); }
};
class ThreadManager { public:
 virtual ~ThreadManager(); virtual void* GetNextTask(unsigned int); virtual void Initialize(bool)=0; virtual bool IsMultithreaded();
 static void Create(); bool ResetEvent(); bool WaitEvent(); static void __stdcall SetThreadName(unsigned int,const char*); static int Get(); static void Destroy(); bool IsShuttingDown(); void StartAndWait(); void RequestShutdown(); bool ClearAllQueues(); bool RemoveTask(Task*); ThreadManager(); void* FUN_004BDE40(); void* CreateThread(const char*,int,int,int); bool QueueTask(Task*,Task*); bool DrainWorkerQueues(); bool StopWorkerThreads();
 std::vector<void*> ThreadManager_data; char threadPad[4];
 TaskQueueVector taskQueues;
 std::vector<void*> list; char listPad[4];
 Event event;
};
void Yield();
}

