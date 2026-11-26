#include <intrin.h>
#include <string.h>

struct Value { int next; unsigned hash; void* data; void FUN_00914EF0(); Value* FUN_009869A0(const Value*); };
struct Table { int count; unsigned mask; Value entries[1]; };
struct Item { char pad[16]; unsigned key; };


struct HashTable { Table* table; void FUN_00915500(unsigned* key); };
// Removes the entry for a key from the table's collision chain.

#pragma function(memcpy)

typedef unsigned char Byte;

__forceinline int Min(int a, int b) {
    return a < b ? a : b;
}

class StreamState {
public:
    char pad0[0x40];
    int position;
    char pad44[8];
    int unk4C;  // Logical read position, which can lag behind the inflater.
    int unk50;  // Next write offset in history.
    int unk54;  // Number of valid bytes in history.
    Byte history[1024];

    int FUN_00916CD0(Byte* out, int count);
    int FUN_00916E00(Byte* out, int count);
    __forceinline void RetainSmall(Byte* out, int bytesRead, int space);
};

__forceinline void StreamState::RetainSmall(Byte* out, int bytesRead, int space) {
    int first = Min(space, bytesRead);
    if (first > 0) {
        memcpy(history + static_cast<volatile int&>(unk50), out, first);
        out += first;
        unk50 += first;
    }
    if (bytesRead > first) {
        unk50 = bytesRead - first;
        memcpy(history, out, bytesRead - first);
    }
    if (unk54 < 1024) {
        unk54 += bytesRead;
        if (unk54 > 1024)
            unk54 = 1024;
    }
}

// Reads buffered bytes after a backward seek, then inflates and retains any new bytes.

class GFileConstants {
public:
    char pad0[0x40];
    int unk40;
    char pad44[8];
    int unk4C;
    char pad50[4];
    int unk54;
    int FUN_00916E00(char*, int);
    int FUN_00916F80(int);
};
void __fastcall FUN_00916C70(void*);
// Seeks forward by reading and discarding data, or moves within the buffer.

namespace GMemory { void __stdcall Free(void*); }
struct FUN_009171F0_Class { int pad[2]; void* unk08; void Clear(); };

class GMutex { public: int opaque; void Lock(); void Unlock(); };
class GWaitCondition { public: int opaque; void NotifyAll(); };
class Waiter { public: char pad0[0x70]; int value70; int value74; char pad78[8]; GMutex mutex; char pad84[0x18]; GWaitCondition condition; void FUN_00917260(int first, int second); };
// Updates two values under a mutex and wakes all waiters.

// Scaleform: returns the object at +0x14 if the test FUN_0090B7F0 accepts it, else NULL; the object's lock at +0x4C is held around the test.

class GLock {
public:
    void Lock();
    void Unlock();
};

bool __fastcall FUN_0090B7F0(long* p);

struct GLockOwner {
    char pad0[0x14];
    long* held;
    char pad1[0x4c - 0x18];
    GLock lock;
};

namespace GMemory { void* __stdcall Alloc(unsigned); }
struct GFxMovieDefImpl;
struct GFxSprite;
struct GFxLogConstants { int value; GFxLogConstants(int x) throw():value(x) {} GFxLogConstants(const GFxLogConstants& x) throw():value(x.value) {} };
struct RefOps { void* unk; void (__fastcall *Release)(void*, int); };
struct Object { virtual void f00(); void FUN_0094E020(); };
struct GFxMovieRoot : Object {
 int unk4; RefOps* refs; char padC[0xb14];
 static void* operator new(unsigned n) { void* p=GMemory::Alloc(n); if (p) { ((int*)p)[1]=0x56471e89; ((unsigned*)p)[2]=0x9fe1234a; } return p; }
 GFxMovieRoot() throw();
 void FUN_00955340(int, GFxSprite*);
 virtual void f00(); virtual void f01(); virtual void f02(); virtual void f03(); virtual void f04(); virtual void f05(); virtual void f06(); virtual void f07(); virtual void f08(); virtual void f09(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19(); virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24(); virtual void f25(); virtual void f26(); virtual void f27(); virtual void f28(); virtual void f29(); virtual float Advance(float, int);
};
struct GFxSprite { char pad[8]; RefOps* refs; char padC[0x1c4]; static void* operator new(unsigned n) { void* p=GMemory::Alloc(n); if (p) { ((int*)p)[1]=0x56471e89; ((unsigned*)p)[2]=0x9fe1234a; } return p; } GFxSprite(void*,GFxMovieDefImpl*,GFxMovieRoot*,void*,GFxLogConstants,int) throw(); void FUN_00964F80(int); };
struct Data { char pad[16]; void* unk10; __forceinline void* Get() throw() { return unk10; } };
struct GFxMovieDefImpl { char pad[0x1c]; Data* unk1C; GFxMovieRoot* FUN_00917C70(bool); };
// Creates a movie root and sprite, then initializes the root.

struct Unnamed_00917E00 {
    char pad0[0x10];
    int unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C;
    int FUN_00917E00(const Unnamed_00917E00& other);
};
// Compares eight fields of two objects.

// From src/ThirdParty_Scaleform/0x00915500_FUN_00915500.cpp
// FUNCTION: 0x00915500
void HashTable::FUN_00915500(unsigned* key) {
    HashTable* volatile self = this;
    _ReadWriteBarrier();
    Table* table = this->table;

    if (table) {
        unsigned k = *key;

        unsigned index = table->mask & k;
        Value* entry = &table->entries[index];
        if (entry->next != -2 && entry->hash == index) {
            unsigned hash = index;
            unsigned prev = -1;
            while (entry->hash != hash || ((Item*)entry->data)->key != k) {
                prev = index;
                index = entry->next;
                if (index == -1) return;
                entry = &table->entries[index];
            }
            if (hash == index) {
                index = entry->next;
                if (index != -1) {
                    Value* replacement = &table->entries[index];
                    entry->FUN_00914EF0();
                    entry->FUN_009869A0(replacement);
                    entry = replacement;
                }
            } else {
                index = entry->next;
                table->entries[prev].next = index;
            }
            entry->FUN_00914EF0();
            --self->table->count;
        }
    }
}

// From src/ThirdParty_Scaleform/0x00916E00_FUN_00916E00.cpp
// FUNCTION: 0x00916E00
int StreamState::FUN_00916E00(Byte* out, int count) {
    volatile int copied = 0;
    if (unk4C < position) {
        int available = position - unk4C;
        int remaining = available > count ? count : available;
        int fromHistory = remaining;
        if (available > unk50) {
            int start = unk54 - available + unk50;
            int first = unk54 - start;
            if (first > remaining)
                first = remaining;
            memcpy(out, history + start, first);
            available -= first;
            remaining -= first;
            out += first;
        }
        if (remaining > 0) {
            memcpy(out, history + unk50 - available, remaining);
            out += remaining;
        }
        count -= fromHistory;
        unk4C += fromHistory;
        copied = fromHistory;
    }

    if (count > 0) {
        int bytesRead = FUN_00916CD0(out, count);
        if (bytesRead >= 1024) {
            unk50 = 1024;
            unk54 = 1024;
            memcpy(history, out + bytesRead - 1024, 1024);
        } else if (bytesRead > 0) {
            RetainSmall(out, bytesRead, 1024 - unk50);
        }
        unk4C = position;
        return copied + bytesRead;
    }
    return copied;
}

// From src/ThirdParty_Scaleform/0x00916F80_FUN_00916F80.cpp
// FUNCTION: 0x00916F80
int GFileConstants::FUN_00916F80(int pos) {
    char buffer[4096];
    int end = unk40;
    if (pos < end) {
        if (pos >= end - unk54) {
            unk4C = pos;
            return pos;
        }
        FUN_00916C70(this);
    } else if (pos > end) {
        unk4C = end;
    }
    while (unk4C < pos) {
        int n = pos - unk4C;
        if (n >= 4096) n = 4096;
        if (!FUN_00916E00(buffer, n)) break;
    }
    return unk4C;
}

// From src/ThirdParty_Scaleform/0x009171F0_FUN_009171F0.cpp
// FUNCTION: 0x009171F0
void FUN_009171F0_Class::Clear() {
    while (unk08) {
        void* next = *(void**)unk08;
        GMemory::Free(unk08);
        unk08 = next;
    }
}

// From src/ThirdParty_Scaleform/0x00917260_FUN_00917260.cpp
// FUNCTION: 0x00917260
void Waiter::FUN_00917260(int first, int second) { mutex.Lock(); value74 = first; value70 = second; condition.NotifyAll(); mutex.Unlock(); }

// From src/ThirdParty_Scaleform/0x009173B0_FUN_009173B0.cpp
// FUNCTION: 0x009173B0
long* __fastcall FUN_009173B0(GLockOwner* self)
{
    self->lock.Lock();
    if (self->held != 0) {
        if (FUN_0090B7F0(self->held)) {
            long* r = self->held;
            self->lock.Unlock();
            return r;
        }
    }
    self->lock.Unlock();
    return 0;
}

// From src/ThirdParty_Scaleform/0x00917C70_FUN_00917C70.cpp
// FUNCTION: 0x00917C70
GFxMovieRoot* GFxMovieDefImpl::FUN_00917C70(bool advance) {
 GFxMovieRoot* root = new GFxMovieRoot;

 if (!root) return 0;
 GFxSprite* sprite = new GFxSprite(unk1C->Get(),this,root,0,0x40000,0);

 if (!sprite) { root->refs->Release(root,0); return 0; }
 sprite->FUN_00964F80(0); root->FUN_00955340(0,sprite); root->FUN_0094E020();
 if (advance) root->Advance(0.0f,0);
 sprite->refs->Release(sprite,0);
 return root;
}

// From src/ThirdParty_Scaleform/0x00917DE0_FUN_00917DE0.cpp
// FUNCTION: 0x00917DE0
unsigned __fastcall FUN_00917DE0(unsigned char* p)
{
    unsigned value = *(unsigned*)(p + 0x2c) ^ *(unsigned*)(p + 0x28) ^
        *(unsigned*)(p + 0x24) ^ *(unsigned*)(p + 0x20) ^
        *(unsigned*)(p + 0x1c) ^ *(unsigned*)(p + 0x18) ^
        *(unsigned*)(p + 0x14) ^ *(unsigned*)(p + 0x10);
    return (value >> 7) ^ value;
}

// From src/ThirdParty_Scaleform/0x00917E00_FUN_00917E00.cpp
// FUNCTION: 0x00917E00
int Unnamed_00917E00::FUN_00917E00(const Unnamed_00917E00& other) {
    return unk10 == other.unk10 && unk14 == other.unk14 &&
        unk18 == other.unk18 && unk1C == other.unk1C &&
        unk20 == other.unk20 && unk24 == other.unk24 &&
        unk28 == other.unk28 && unk2C == other.unk2C;
}
