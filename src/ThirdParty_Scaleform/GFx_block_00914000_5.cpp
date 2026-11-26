
class GMutex { public: char pad[0x1c]; void Lock(); void Unlock(); };
class GWaitCondition { public: void Wait(GMutex* mutex, int timeout); };
class Waiter {
public:
    int pad0[0x1c];
    int value70;
    int value74;
    int pad78[2];
    GMutex mutex;
    GWaitCondition condition;
    void FUN_009172D0();
};

// Waits until the value at +0x70 exceeds one while holding the mutex.

struct GMemory { static void* __stdcall Alloc(unsigned size); };
struct FUN_00917220 {
    unsigned char* current;
    unsigned remaining;
    unsigned* head;
    unsigned* Add(unsigned size);
    void* FUN_00917640(unsigned size);
};
// Allocates space from a linked block, or a separate block for large requests.

class GLock {
public:
    void Lock();
    void Unlock();
};

class GArrayHolder {
public:
    int pad0[16];
    unsigned* entries;
    unsigned count;
    int pad1;
    GLock lock;

    unsigned Get(unsigned index);
};

struct Entry { int next; int hash; int state; int unkC; };
struct Table { int entryCount; unsigned sizeMask; };
struct Hash { Table* pTable; };
struct Iterator {
    Hash* pHash; unsigned Index;
    void FUN_00917FB0();
};
// Advances a hash iterator to the next non-empty entry.

// From src/ThirdParty_Scaleform/0x009172D0_FUN_009172D0.cpp
// FUNCTION: 0x009172D0
void Waiter::FUN_009172D0() {
    int threshold = 1;
    if (value70 > threshold) return;
    mutex.Lock();
    if (value70 <= threshold) {
        do {
            condition.Wait(&mutex, -1);
        } while (value70 <= threshold);
    }
    mutex.Unlock();
}

// From src/ThirdParty_Scaleform/0x00917640_FUN_00917640.cpp
// FUNCTION: 0x00917640
void* FUN_00917220::FUN_00917640(unsigned size) {
    if (size > 0xffa) return Add(size);
    if (size > remaining) {
        unsigned* p = (unsigned*)GMemory::Alloc(0x1ff8);
        if (!p) return 0;
        *p = (unsigned)head;
        head = p;
        current = (unsigned char*)(p + 1);
        remaining = 0x1ff4;
    }
    unsigned char* result = current;
    remaining -= size;
    current += size;
    return result;
}

// From src/ThirdParty_Scaleform/0x00917DA0_FUN_00917DA0.cpp
// FUNCTION: 0x00917DA0
unsigned GArrayHolder::Get(unsigned index)
{
    lock.Lock();
    if (!(index < count)) {
        lock.Unlock();
        return 0;
    }
    unsigned value = entries[index];
    lock.Unlock();
    return value;
}

// From src/ThirdParty_Scaleform/0x00917FB0_FUN_00917FB0.cpp
// FUNCTION: 0x00917FB0
void Iterator::FUN_00917FB0() {
    if (Index <= pHash->pTable->sizeMask) {
        Index++;
        while (Index <= pHash->pTable->sizeMask) {
            if (((Entry*)pHash->pTable)[Index].state != -2) break;
            Index++;
        }
    }
}
