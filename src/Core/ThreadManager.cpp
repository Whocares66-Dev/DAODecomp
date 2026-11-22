#include "../../include/Multithreading/ThreadManager.h"
// The derived header carries an older snapshot of its dependency layouts.
// Keep those declarations distinct from the consolidated manager declarations.
#define Thread DAThreadManagerThread
#define ECDynArray DAThreadManagerArray
#define ThreadManager DAThreadManagerBase
#include "Eclipse/DAThreadManager.h"
#undef ThreadManager
#undef ECDynArray
#undef Thread
extern void* g_threadManager;
extern "C" char* __cdecl _strdup(const char*);
struct ThreadNameInfo { unsigned int dwType; char* szName; unsigned int dwThreadID; unsigned int dwFlags; };
namespace Multithreading { class TaskQueue { public: TaskQueue(); char pad0[0x30]; }; }
void* operator_new(unsigned int);
void* __cdecl memset(void*,int,unsigned int);
extern void* DAT_00C2B594;
class Unnamed_004BDE40 { public: char pad[0x30]; Unnamed_004BDE40(); };
__forceinline void* operator new(unsigned int,void* p) { return p; }
namespace Multithreading {
template<class T> class ThreadArrayView {
public:
    int unk0;
    T* first;
    T* last;
    T* limit;
    class iterator {
    public:
        ThreadArrayView* cont;
        T* ptr;
        __forceinline iterator(T* p, ThreadArrayView* v) {
            if (!(v == 0 || (v->first <= p && p <= v->last))) _invalid_parameter_noinfo();
            cont = v;
            ptr = p;
        }
        __forceinline T& operator*() const {
            if (cont == 0) _invalid_parameter_noinfo();
            if (!(ptr < cont->last)) _invalid_parameter_noinfo();
            return *ptr;
        }
        __forceinline iterator& operator+=(int off) {
            if (cont == 0) _invalid_parameter_noinfo();
            if (!(ptr + off <= cont->last && ptr + off >= cont->first)) _invalid_parameter_noinfo();
            ptr += off;
            return *this;
        }
        __forceinline iterator operator-(int off) const {
            iterator tmp = *this;
            return tmp += -off;
        }
    };
    unsigned size() const { return first == 0 ? 0 : last - first; }
    bool empty() const { return size() == 0; }
    iterator begin() { return iterator(first, this); }
    iterator end() { return iterator(last, this); }
    T& front() { return *begin(); }
    T& back() { return *(end() - 1); }
    T* Begin() { return !empty() ? &front() : 0; }
    T* End() { return !empty() ? &back() + 1 : 0; }
};
class QueueArrayView {
public:
    int alval;
    QueueSlot** first;
    QueueSlot** last;
    QueueSlot** endp;

    class iterator {
    public:
        QueueArrayView* cont;
        QueueSlot** ptr;
        iterator(QueueSlot** p, QueueArrayView* v) {
            if (!(v == 0 || (v->first <= p && p <= v->last))) _invalid_parameter_noinfo();
            cont = v;
            ptr = p;
        }
        QueueSlot*& operator*() const {
            if (cont == 0) _invalid_parameter_noinfo();
            if (!(ptr < cont->last)) _invalid_parameter_noinfo();
            return *ptr;
        }
        iterator& operator+=(int off) {
            if (cont == 0) _invalid_parameter_noinfo();
            if (!(ptr + off <= cont->last && ptr + off >= cont->first)) _invalid_parameter_noinfo();
            ptr += off;
            return *this;
        }
        iterator operator-(int off) const {
            iterator tmp = *this;
            return tmp += -off;
        }
    };

    unsigned size() const { return first == 0 ? 0 : last - first; }
    bool empty() const { return size() == 0; }
    iterator begin() { return iterator(first, this); }
    iterator end() { return iterator(last, this); }
    QueueSlot*& front() { return *begin(); }
    QueueSlot*& back() { return *(end() - 1); }

    QueueSlot** Begin() { return !empty() ? &front() : 0; }
    QueueSlot** End() { return !empty() ? &back() + 1 : 0; }
};
template<class T> class DrainArrayView {
public:
 int unk0; T* first; T* last; int unkC;
 static T s_default;
 unsigned size() const { if (first == 0) return 0; return last-first; }
 T& operator[](unsigned i) { if (i < size()) { if (i >= size()) _invalid_parameter_noinfo(); return first[i]; } return ECBase::ECDynArray<T>::s_default; }
 class iterator {
 public:
  DrainArrayView* cont; T* ptr;
  iterator(T* p, DrainArrayView* v) {
   if (!(v != 0 && v->first <= p && p <= v->last)) _invalid_parameter_noinfo();
   cont=v; ptr=p;
  }
  T& operator*() const {
   if (cont == 0) _invalid_parameter_noinfo();
   if (!(ptr < cont->last)) _invalid_parameter_noinfo();
   return *ptr;
  }
  iterator& operator+=(int off) {
   if (cont == 0) _invalid_parameter_noinfo();
   if (!(ptr+off <= cont->last && ptr+off >= cont->first)) _invalid_parameter_noinfo();
   ptr+=off; return *this;
  }
  iterator operator-(int off) const { iterator tmp=*this; return tmp += -off; }
 };
 T& front() { return *iterator(first,this); }
 T& back() { return *(iterator(last,this)-1); }
 T* begin() { return size() ? &front() : 0; }
 T* end() { return size() ? &back()+1 : 0; }

};
}
class VectorView { public: int unk0; void** first; void** last; void** end; __forceinline int size() { if (!first) return 0; return last-first; } };
class Stub { public: unsigned char flag; unsigned int GetDword_0x4_OfArg(const void*); };
// From src/Core/0x004010C0_Multithreading_ThreadManager_Create.cpp
// FUNCTION: 0x004010C0
void Multithreading::ThreadManager::Create()
{
    Eclipse::DAThreadManager* local = new Eclipse::DAThreadManager();
    g_threadManager = local;
}

// From src/Core/0x004BBD50_Multithreading_ThreadManager_ResetEvent.cpp
// FUNCTION: 0x004BBD50
bool Multithreading::ThreadManager::ResetEvent() {
    return event.Reset();
}

// From src/Core/0x004BBD60_Multithreading_ThreadManager_WaitEvent.cpp
// FUNCTION: 0x004BBD60
bool Multithreading::ThreadManager::WaitEvent() {
    return event.Wait(0xffffffff);
}

// From src/Core/0x004BBD70_Multithreading_ThreadManager_SetThreadName.cpp
// FUNCTION: 0x004BBD70
void __stdcall Multithreading::ThreadManager::SetThreadName(unsigned int threadId, const char* name)
{
    ThreadNameInfo info;
    info.dwType = 0x1000;
    info.szName = _strdup(name);
    info.dwThreadID = threadId;
    info.dwFlags = 0;
    __try {
        RaiseException(0x406d1388, 0, 4, (ULONG_PTR*)&info);
    } __except (EXCEPTION_CONTINUE_EXECUTION) {
    }
}

// From src/Core/0x004BBE00_Multithreading_ThreadManager_Get.cpp
// FUNCTION: 0x004BBE00
int Multithreading::ThreadManager::Get()
{
    return (int)g_threadManager;
}

// From src/Core/0x004BBE10_Multithreading_ThreadManager_Destroy.cpp
// FUNCTION: 0x004BBE10
void __cdecl Multithreading::ThreadManager::Destroy(void)
{
    if (g_threadManager != 0) {
        delete (Multithreading::ThreadManager*)g_threadManager;
        g_threadManager = 0;
    }
}

// From src/Core/0x004BBE30_Multithreading_ThreadManager_IsShuttingDown.cpp
// FUNCTION: 0x004BBE30
bool Multithreading::ThreadManager::IsShuttingDown() {
    return event.Wait(0);
}

// From src/Core/0x004BC2F0_Multithreading_ThreadManager_StartAndWait.cpp
// FUNCTION: 0x004BC2F0
void Multithreading::ThreadManager::StartAndWait() {
    for (Thread** cur = ((ThreadArrayView<Thread*>*)&ThreadManager_data)->Begin(); cur != ((ThreadArrayView<Thread*>*)&ThreadManager_data)->End(); ++cur) {
        (*cur)->Resume();
    }
    event.unk5 = true;
    event.Wait(0xffffffff);
}

// From src/Core/0x004BC3A0_Multithreading_ThreadManager_RequestShutdown.cpp
// FUNCTION: 0x004BC3A0
void Multithreading::ThreadManager::RequestShutdown() { event.Set(); Thread** cur=((ThreadArrayView<Thread*>*)&list)->Begin(); while (cur != ((ThreadArrayView<Thread*>*)&list)->End()) { ((Semaphore*)((char*)*cur+0x20))->Release(1); ++cur; } }

// From src/Core/0x004BC6A0_Multithreading_ThreadManager_ClearAllQueues.cpp
// FUNCTION: 0x004BC6A0
bool Multithreading::ThreadManager::ClearAllQueues()
{
    for (QueueSlot** it = ((QueueArrayView*)&taskQueues)->Begin(); it != ((QueueArrayView*)&taskQueues)->End(); ++it) {
        QueueSlot* s = *it;
        s->mutex.Lock(-1);
        while (!s->map.IsEmpty()) {
            s->map.PopFront();
        }
        s->mutex.Unlock();
    }
    return true;
}

// From src/Core/0x004BD4B0_Multithreading_ThreadManager_RemoveTask.cpp
// FUNCTION: 0x004BD4B0
bool Multithreading::ThreadManager::RemoveTask(Task* task) {
    QueueSlot* m = ((QueueSlot**)&taskQueues.pad0[4])[task->priority];
    if (m == 0) {
        return false;
    }
    m->mutex.Lock(-1);
    bool removed = m->map.Remove(task);
    if (removed) {
        m->sem.Wait(0);
    }
    m->mutex.Unlock();
    return removed;
}

// From src/Core/0x004BE090_Multithreading_ThreadManager_ThreadManager.cpp
// FUNCTION: 0x004BE090
Multithreading::ThreadManager::ThreadManager()
    : ThreadManager_data(0), taskQueues(0), list(0), event(0, 1) {
    Multithreading::TaskQueueVector* tq = &taskQueues;
    event.flag64 = 0;
    event.flag65 = 0;
    Multithreading::TaskQueue* local14;
    local14 = new Multithreading::TaskQueue();
    tq->push_back(local14);
    void** dst = (void**)&taskQueues.pad0[4];
    memset(dst, 0, 0x2c);
    void** puVar2 = (void**)tq->last;
    int count = 0;
    if (puVar2 == 0 || (count = ((int)tq->end - (int)puVar2) >> 2) == 0) {
        puVar2 = (void**)&DAT_00C2B594;
    } else {
        if (!((unsigned int)count > 0)) _invalid_parameter_noinfo();
        puVar2 = (void**)tq->last;
    }
    *dst = *puVar2;
}

// From src/Core/0x004BE1A0_Multithreading_ThreadManager_CreateThread.cpp
// FUNCTION: 0x004BE1A0
void* Multithreading::ThreadManager::CreateThread(const char* name, int pooled, int kind, int unknown)
{
    bool zero = ((VectorView*)&ThreadManager_data)->size() == 0;
    name = (const char*)new Multithreading::Thread(
        ((VectorView*)&ThreadManager_data)->size(),
        (const wchar_t*)name, zero, unknown, true);
    ThreadManager_data.push_back((void* const&)name);
    if (!pooled) {
        name = (const char*)new Unnamed_004BDE40();
        (*(ECBase::ECDynArray<void*>*)&taskQueues).push_back((void* const&)name);
        void** value = (*(ECBase::ECDynArray<void*>*)&taskQueues).Back();
        list.push_back(*value);
        void** puVar5 = (void**)(*(ECBase::ECDynArray<void*>*)&taskQueues).Back();
        ((unsigned int*)&taskQueues.pad0[4])[kind] = (unsigned int)*puVar5;
        return (void*)kind;
    }
    void** puVar5 = (void**)(*(ECBase::ECDynArray<void*>*)&taskQueues).last;
    if (puVar5 == 0 || ((void**)(*(ECBase::ECDynArray<void*>*)&taskQueues).std::vector<void*>::end - puVar5) == 0) {
        puVar5 = &DAT_00C2B594;
    } else {
        if ((unsigned)((void**)(*(ECBase::ECDynArray<void*>*)&taskQueues).std::vector<void*>::end - puVar5) <= 0) _invalid_parameter_noinfo();
        puVar5 = (void**)(*(ECBase::ECDynArray<void*>*)&taskQueues).last;
    }
    list.push_back(*puVar5);
    puVar5 = (void**)(*(ECBase::ECDynArray<void*>*)&taskQueues).last;
    if (puVar5 == 0 || ((void**)(*(ECBase::ECDynArray<void*>*)&taskQueues).std::vector<void*>::end - puVar5) == 0) {
        puVar5 = &DAT_00C2B594;
    } else {
        if ((unsigned)((void**)(*(ECBase::ECDynArray<void*>*)&taskQueues).std::vector<void*>::end - puVar5) <= 0) _invalid_parameter_noinfo();
        puVar5 = (void**)(*(ECBase::ECDynArray<void*>*)&taskQueues).last;
    }
    ((unsigned int*)&taskQueues.pad0[4])[kind] = (unsigned int)*puVar5;
    return puVar5;
}

// From src/Core/0x004BE560_Multithreading_ThreadManager_ThreadManager.cpp
// FUNCTION: 0x004BE560
Multithreading::ThreadManager::~ThreadManager() {
    ((ECBase::ECDynArray<Thread*>*)&ThreadManager_data)->DeleteAllVirtual(0);
    taskQueues.DeleteAll(false);
}

// From src/Core/0x004BE610_Multithreading_ThreadManager_QueueTask.cpp
// FUNCTION: 0x004BE610
bool Multithreading::ThreadManager::QueueTask(Task* waiter, Task* task)
{
    if (task != 0) {
        task->unk4 = 1;
    }
    Task* arg = waiter;
    arg->unk8 = task;
    QueueSlot* slot = ((QueueSlot**)&taskQueues.pad0[4])[arg->index];
    if (slot == 0) {
        arg->f1();
        return true;
    }
    slot->mutex.Lock(-1);
    Stub s;
    s.flag = 0;
    unsigned int key = s.GetDword_0x4_OfArg(arg);
    std::deque<Task*>* q = (*(std::map<unsigned int, std::deque<Task*>, std::greater<unsigned int> >*)&slot->queues)[key];
    q->push_back(waiter);
    slot->mutex.Unlock();
    int count = arg->GetCount();
    slot->sem.Release(count);
    return true;
}

// From src/Core/0x004BE6A0_Multithreading_ThreadManager_DrainWorkerQueues.cpp
// FUNCTION: 0x004BE6A0
bool Multithreading::ThreadManager::DrainWorkerQueues() {
 QueueSlot* saved = ((QueueSlot**)&taskQueues.pad0[4])[1];
 for (unsigned i=0;i<11;++i) if (i != 1) ((QueueSlot**)&taskQueues.pad0[4])[i]=0;
 unsigned count=((DrainArrayView<QueueSlot*>*)&taskQueues)->size();
 for (unsigned i=0;i<count;++i) {
  QueueSlot* slot=(*(DrainArrayView<QueueSlot*>*)&taskQueues)[i];
  if (slot != saved && slot) {
   slot->mutex.Lock(-1);
   while (!slot->queues.IsEmpty()) {
    Task* task=slot->queues.Front();
    slot->queues.PopFront();
    QueueTask(task,task->unk8);
   }
   slot->mutex.Unlock();
  }
 }
 for (Thread** it=((DrainArrayView<Thread*>*)&ThreadManager_data)->begin(); it != ((DrainArrayView<Thread*>*)&ThreadManager_data)->end(); ++it) {
  if ((!event.unk4 && !(*it)->unk52) || event.unk4) (*it)->WaitForExit();
 }
 while (!event.unk4) { Thread* thread = (*(DrainArrayView<Thread*>*)&ThreadManager_data)[0]; if (thread->unk52 && thread->unk54) break; Yield(); }
 return true;
}

// From src/Core/0x004BE860_Multithreading_ThreadManager_StopWorkerThreads.cpp
// FUNCTION: 0x004BE860
bool Multithreading::ThreadManager::StopWorkerThreads() {
    bool result = true;
    event.unk4 = true;
    if (!DrainWorkerQueues() || !ClearAllQueues()) {
        result = false;
    }
    ((ECBase::ECDynArray<Thread*>*)&ThreadManager_data)->DeleteAllVirtual(0);
    return result;
}

