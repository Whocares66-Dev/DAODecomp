#include "GZLibFile.h"
#include <intrin.h>
#include <string.h>

struct Value
{
    int next;
    unsigned hash;
    void *data;
    void FUN_00914EF0();
    Value *FUN_009869A0(const Value *);
};
struct Table
{
    int count;
    unsigned mask;
    Value entries[1];
};
struct Item
{
    char pad[16];
    unsigned key;
};

struct HashTable
{
    Table *table;
    void FUN_00915500(unsigned *key);
};
// Removes the entry for a key from the table's collision chain.

#pragma function(memcpy)

typedef unsigned char Byte;

__forceinline int Min(int a, int b)
{
    return a < b ? a : b;
}

__forceinline void StreamState::RetainSmall(Byte *out, int bytesRead, int space)
{
    int first = Min(space, bytesRead);
    if (first > 0)
    {
        memcpy(history + static_cast<volatile int &>(historyWriteOffset), out, first);
        out += first;
        historyWriteOffset += first;
    }
    if (bytesRead > first)
    {
        historyWriteOffset = bytesRead - first;
        memcpy(history, out, bytesRead - first);
    }
    if (historySize < 1024)
    {
        historySize += bytesRead;
        if (historySize > 1024)
            historySize = 1024;
    }
}

// Reads buffered bytes after a backward seek, then inflates and retains any new
// bytes.

void __fastcall FUN_00916C70(StreamState *);
// Seeks forward by reading and discarding data, or moves within the buffer.

struct FUN_009171F0_Class
{
    int pad[2];
    void *unk08;
    void Clear();
};

class GMutex
{
  public:
    int opaque;
    void Lock();
    void Unlock();
};
class GWaitCondition
{
  public:
    int opaque;
    void NotifyAll();
};
class Waiter
{
  public:
    char pad0[0x70];
    int value70;
    int value74;
    char pad78[8];
    GMutex mutex;
    char pad84[0x18];
    GWaitCondition condition;
    void FUN_00917260(int first, int second);
};
// Updates two values under a mutex and wakes all waiters.

// Scaleform: returns the object at +0x14 if the test FUN_0090B7F0 accepts it,
// else NULL; the object's lock at +0x4C is held around the test.

class GLock
{
  public:
    void Lock();
    void Unlock();
};

bool __fastcall FUN_0090B7F0(long *p);

struct GLockOwner
{
    char pad0[0x14];
    long *held;
    char pad1[0x4c - 0x18];
    GLock lock;
};

struct GFxMovieDefImpl;
struct GFxSprite;
struct GFxLogConstants
{
    int value;
    GFxLogConstants(int x) throw() : value(x)
    {
    }
    GFxLogConstants(const GFxLogConstants &x) throw() : value(x.value)
    {
    }
};
struct RefOps
{
    void *unk;
    void(__fastcall *Release)(void *, int);
};
struct Object
{
    virtual void f00();
    void FUN_0094E020();
};
struct GFxMovieRoot : Object
{
    int unk4;
    RefOps *refs;
    char padC[0xb14];
    static void *operator new(unsigned n)
    {
        void *p = GMemory::Alloc(n);
        if (p)
        {
            ((int *)p)[1] = 0x56471e89;
            ((unsigned *)p)[2] = 0x9fe1234a;
        }
        return p;
    }
    GFxMovieRoot() throw();
    void FUN_00955340(int, GFxSprite *);
    virtual void f00();
    virtual void f01();
    virtual void f02();
    virtual void f03();
    virtual void f04();
    virtual void f05();
    virtual void f06();
    virtual void f07();
    virtual void f08();
    virtual void f09();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual float Advance(float, int);
};
struct GFxSprite
{
    char pad[8];
    RefOps *refs;
    char padC[0x1c4];
    static void *operator new(unsigned n)
    {
        void *p = GMemory::Alloc(n);
        if (p)
        {
            ((int *)p)[1] = 0x56471e89;
            ((unsigned *)p)[2] = 0x9fe1234a;
        }
        return p;
    }
    GFxSprite(void *, GFxMovieDefImpl *, GFxMovieRoot *, void *, GFxLogConstants, int) throw();
    void FUN_00964F80(int);
};
struct Data
{
    char pad[16];
    void *unk10;
    __forceinline void *Get() throw()
    {
        return unk10;
    }
};
struct GFxMovieDefImpl
{
    char pad[0x1c];
    Data *unk1C;
    GFxMovieRoot *CreateInstance(bool);
};
// Creates a movie root and sprite, then initializes the root.

struct Unnamed_00917E00
{
    char pad0[0x10];
    int unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C;
    int FUN_00917E00(const Unnamed_00917E00 &other);
};
// Compares eight fields of two objects.

// From src/ThirdParty_Scaleform/0x00916E00_FUN_00916E00.cpp
// FUNCTION: 0x00916E00
int StreamState::FUN_00916E00(Byte *out, int count)
{
    volatile int copied = 0;
    if (readPosition < inflatedPosition)
    {
        int available = inflatedPosition - readPosition;
        int remaining = available > count ? count : available;
        int fromHistory = remaining;
        if (available > historyWriteOffset)
        {
            int start = historySize - available + historyWriteOffset;
            int first = historySize - start;
            if (first > remaining)
                first = remaining;
            memcpy(out, history + start, first);
            available -= first;
            remaining -= first;
            out += first;
        }
        if (remaining > 0)
        {
            memcpy(out, history + historyWriteOffset - available, remaining);
            out += remaining;
        }
        count -= fromHistory;
        readPosition += fromHistory;
        copied = fromHistory;
    }

    if (count > 0)
    {
        int bytesRead = FUN_00916CD0(out, count);
        if (bytesRead >= 1024)
        {
            historyWriteOffset = 1024;
            historySize = 1024;
            memcpy(history, out + bytesRead - 1024, 1024);
        }
        else if (bytesRead > 0)
        {
            RetainSmall(out, bytesRead, 1024 - historyWriteOffset);
        }
        readPosition = inflatedPosition;
        return copied + bytesRead;
    }
    return copied;
}

// From src/ThirdParty_Scaleform/0x00916F80_FUN_00916F80.cpp
// FUNCTION: 0x00916F80
int StreamState::FUN_00916F80(int pos)
{
    unsigned char buffer[4096];
    int end = inflatedPosition;
    if (pos < end)
    {
        if (pos >= end - historySize)
        {
            readPosition = pos;
            return pos;
        }
        FUN_00916C70(this);
    }
    else if (pos > end)
    {
        readPosition = end;
    }
    while (readPosition < pos)
    {
        int n = pos - readPosition;
        if (n >= 4096)
            n = 4096;
        if (!FUN_00916E00(buffer, n))
            break;
    }
    return readPosition;
}

// From src/ThirdParty_Scaleform/0x00917C70_FUN_00917C70.cpp
// FUNCTION: 0x00917C70
GFxMovieRoot *GFxMovieDefImpl::CreateInstance(bool advance)
{
    GFxMovieRoot *root = new GFxMovieRoot;

    if (!root)
        return 0;
    GFxSprite *sprite = new GFxSprite(unk1C->Get(), this, root, 0, 0x40000, 0);

    if (!sprite)
    {
        root->refs->Release(root, 0);
        return 0;
    }
    sprite->FUN_00964F80(0);
    root->FUN_00955340(0, sprite);
    root->FUN_0094E020();
    if (advance)
        root->Advance(0.0f, 0);
    sprite->refs->Release(sprite, 0);
    return root;
}

// From src/ThirdParty_Scaleform/0x00917DE0_FUN_00917DE0.cpp
// FUNCTION: 0x00917DE0
unsigned __fastcall FUN_00917DE0(unsigned char *p)
{
    unsigned value = *(unsigned *)(p + 0x2c) ^ *(unsigned *)(p + 0x28) ^ *(unsigned *)(p + 0x24) ^
                     *(unsigned *)(p + 0x20) ^ *(unsigned *)(p + 0x1c) ^ *(unsigned *)(p + 0x18) ^
                     *(unsigned *)(p + 0x14) ^ *(unsigned *)(p + 0x10);
    return (value >> 7) ^ value;
}

// From src/ThirdParty_Scaleform/0x00917E00_FUN_00917E00.cpp
// FUNCTION: 0x00917E00
int Unnamed_00917E00::FUN_00917E00(const Unnamed_00917E00 &other)
{
    return unk10 == other.unk10 && unk14 == other.unk14 && unk18 == other.unk18 && unk1C == other.unk1C &&
           unk20 == other.unk20 && unk24 == other.unk24 && unk28 == other.unk28 && unk2C == other.unk2C;
}
