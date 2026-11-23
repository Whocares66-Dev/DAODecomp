#include "../../include/CommandPool.h"
#include <xutility>

template<class T>
inline T& ECBase::ECDynArray<T>::operator[](unsigned int n) {
    if (!(n < size())) _invalid_parameter_noinfo();
    return *(T*)(reinterpret_cast<int>(first) + n * 4);
}

template<class T>
__forceinline T* ECBase::ECDynArray<T>::GetAt(unsigned int index) {
    if (index < static_cast<unsigned int>(size())) {
        if (!(index < static_cast<unsigned int>(size()))) _invalid_parameter_noinfo();
        return reinterpret_cast<T*>(reinterpret_cast<unsigned int>(first) + index * sizeof(T));
    }
    return &s_default;
}


struct Core {
    template<class T> int VectorIndexOf(T* value);
};

struct PoolOwner {
    int unk0;
    CommandPool pool;
};

struct ServiceHolder {
    char pad0[0x6c];
    PoolOwner* owner;
};

struct ClientExoApp {
    char pad0[0x1ac];
    ServiceHolder* holder;
};

extern ClientExoApp* g_clientExoApp;

void* operator_new(unsigned int size);


struct ListQueue {
    int unk0;
    int unk4;
    int count;
    unsigned int PopFront();
};

void __cdecl operator_delete(void* p);

void Command::SetSequence(unsigned short s) { sequence = s; }

// From src/Game/0x0066DE30_CommandPool_Release.cpp
// FUNCTION: 0x0066DE30
void CommandPool::Release(unsigned int* param_1)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = (unsigned int)((Core*)&records)->VectorIndexOf(param_1);
    if (idx == 0xffffffff) {
        return;
    }
    if (idx >= usedCount) {
        return;
    }
    ((Command*)*param_1)->FreeData();
    usedCount = usedCount - 1;
    *(Command**)((ECBase::ECDynArray<Command*>*)&records)->At(idx) = *(Command**)((ECBase::ECDynArray<Command*>*)&records)->At(usedCount);
    *(Command**)((ECBase::ECDynArray<Command*>*)&records)->At(usedCount) = (Command*)*param_1;
    *param_1 = 0;
}

// From src/Game/0x0066E3A0_CommandPool_ReleaseCommand.cpp
// FUNCTION: 0x0066E3A0
void __stdcall CommandPool::ReleaseCommand(void* command)
{
    if (*(int*)command != 0) {
        ServiceHolder* h = g_clientExoApp->holder;
        h->owner->pool.Release(command);
        return;
    }
}

// From src/Game/0x006744E0_CommandPool_AddBlock.cpp
// FUNCTION: 0x006744E0
bool CommandPool::AddBlock(unsigned int count)
{
    unsigned int n = count;
    if (n <= 1) {
        n = 1;
    }
    Command* block = static_cast<Command*>(operator_new(n * sizeof(Command)));
    if (block == 0) {
        return false;
    }
    blocks.push_back(static_cast<void*>(block));
    ECBase::ECDynArray<Command*>* list = (ECBase::ECDynArray<Command*>*)&records;
    int used = list->size();
    list->resize(used + n);
    for (unsigned int i = 0; i < n; ++i) {
        *list->GetAt(used + i) = block + i;
    }
    return true;
}

// From src/Game/0x006749A0_CommandPool_TakeFreeCommand.cpp
// FUNCTION: 0x006749A0
void* CommandPool::TakeFreeCommand()
{
    Command* result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1)) {
        unsigned int count = ((ECBase::ECDynArray<Command*>*)&records)->size();
        unsigned int idx = usedCount;
        if (idx < count) {
            usedCount = idx + 1;
            result = *(Command**)((ECBase::ECDynArray<Command*>*)&records)->At(idx);
        } else {
            if (count <= 1) {
                count = 1;
            }
            if (AddBlock(count)) {
                idx = usedCount;
                usedCount = idx + 1;
                result = *(Command**)((ECBase::ECDynArray<Command*>*)&records)->At(idx);
            }
        }
        lock.Unlock();
    }
    return result;
}

// From src/Game/0x00674A90_CommandPool_AllocateCommand.cpp
// FUNCTION: 0x00674A90
void* CommandPool::AllocateCommand()
{
    Command* c = (Command*)TakeFreeCommand();
    if (c != 0) {
        new (c) Command();
    }
    return c;
}

// From src/Game/0x00698420_CommandPool_ReleaseQueue.cpp
// FUNCTION: 0x00698420
void CommandPool::ReleaseQueue(void* listQueue)
{
    ListQueue* q = (ListQueue*)listQueue;
    while (q->count != 0) {
        unsigned int item = q->PopFront();
        Release(&item);
    }
}

// From src/Game/0x00745A90_CommandPool_ReleaseAll.cpp
// FUNCTION: 0x00745A90
void CommandPool::ReleaseAll()
{
    unsigned int i = 0;
    if (usedCount > 0) {
        do {
            Command** ref;
            if (i < ((ECBase::ECDynArray<Command*>*)&records)->size()) {
                ref = (Command**)records.first + i;
            } else {
                ref = &ECBase::ECDynArray<Command*>::s_default;
            }
            Release(ref);
            ++i;
        } while (i < usedCount);
    }
    usedCount = 0;
}

// From src/Game/0x00745BA0_CommandPool_CommandPool.cpp
// FUNCTION: 0x00745BA0
CommandPool::~CommandPool()
{
    ReleaseAll();
    unsigned int i = 0;
    if (((std::vector<unsigned int>*)this)->size() > 0) {
        do {
            ECBase::ECDynArray<void*>* b = (ECBase::ECDynArray<void*>*)&blocks;
            operator_delete(*(void**)b->At(i));
            ++i;
        } while (i < ((std::vector<unsigned int>*)this)->size());
    }
}

// From src/Game/0x00746490_CommandPool_CommandPool.cpp
// FUNCTION: 0x00746490
CommandPool::CommandPool(unsigned int initialBlocks)
    : blocks(0), records(0), usedCount(0), mutex(false, 0)
{
    if (initialBlocks > 0) {
        AddBlock(initialBlocks);
    }
}

// From src/Game/0x007468C0_CommandPool_New.cpp
// FUNCTION: 0x007468C0
Command* CommandPool::New()
{
    Command* cmd = (Command*)((CommandPool*)((char*)this + 4))->AllocateCommand();
    unsigned short& sequence = *(unsigned short*)((char*)this + 0x48);
    unsigned short seq = sequence;
    unsigned short use;
    if (seq > 0) {
        use = seq;
        sequence = seq + 1;
    } else {
        use = 1;
        sequence = use;
    }
    cmd->SetSequence(use);
    return cmd;
}



