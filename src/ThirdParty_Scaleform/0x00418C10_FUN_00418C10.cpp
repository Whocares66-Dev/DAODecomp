#include <new>
#include <windows.h>
#include "GAcquireInterface.h"  // verified class header (tools/adopt.py)





class GThread;
struct Table;

struct HashTable {
    Table* table;
    GMutex mutex;
    GWaitCondition cond;
    DWORD threadId;

    __forceinline HashTable() throw() : table(0), mutex(true, false) {
        threadId = GetCurrentThreadId();
    }

    void FUN_00972D00(GThread** key, unsigned hash);

    __forceinline void Add(GThread* key) {
        {
            GThread* entry = key;
            mutex.Lock();
            FUN_00972D00(&entry, (reinterpret_cast<unsigned>(key) >> 6) ^ reinterpret_cast<unsigned>(key));
        }
        mutex.Unlock();
    }
};

extern HashTable* volatile DAT_00C1D3E4;

// Registers a starting thread in the mutex-protected thread table, creating the table on first use.
// FUNCTION: 0x00418C10
void FUN_00418C10(GThread* volatile key) {
    if (!DAT_00C1D3E4) {
        void* p = GMemory::Alloc(sizeof(HashTable));
        DAT_00C1D3E4 = p ? new (p) HashTable() : 0;
    }
    HashTable* state = DAT_00C1D3E4;
    GThread* thread = key;
    state->Add(thread);
}
