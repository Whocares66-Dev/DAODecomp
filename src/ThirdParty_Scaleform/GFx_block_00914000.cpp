#include "gfx/GThreads.h"
#include "GZLibFile.h"
// The barrier intrinsics; <intrin.h> itself clashes with <windows.h> in VC8.
extern "C" void _ReadWriteBarrier(void);
extern "C" void _ReadBarrier(void);
#pragma intrinsic(_ReadWriteBarrier, _ReadBarrier)

struct Image
{
    virtual void unused();
    virtual void *Load(const char *);
};
struct Resource
{
    int unk0, unk4;
    void **unk8;
};
struct Wrapper
{
    char pad[28];
    Wrapper *FUN_00913D70(Resource *, int);
};
struct Log
{
    char pad[20];
};
void FUN_00913CB0(void *, const char *, ...);
Resource *FUN_00913AE0();
// Loads an image and wraps the resulting resource.

struct RefObject
{
    int unk0, unk4;
    struct Callbacks *unk8;
};
struct Callbacks
{
    void(__thiscall *add)(RefObject *);
    void(__fastcall *release)(RefObject *, int);
};
struct Value
{
    unsigned unk0, unk4;
    RefObject *unk8;
    Value *FUN_009869A0(const Value *);
};
struct Table
{
    unsigned count, mask;
    Value entries[1];
};

struct Buffer
{
    Table *table;
    void FUN_00915360();
    void FUN_00914F10(RefObject **value, unsigned hash);
};
// Inserts a reference into a hash table, relocating an existing entry when
// needed.

struct HashObject
{
    int pad[4];
    int value;
};
struct HashNode
{
    int next;
    int key;
    HashObject *object;
};
struct HashTable
{
    HashNode *entries;
    int Find(const int *value, int index);
};

// Walks a hash chain and returns the matching entry index.

class ScaleformState
{
  public:
    unsigned char pad[0x15];
    unsigned char unk15;
    int FUN_00915F70(int);
    int FUN_00916080(int);
    void FUN_009165C0(float *out);
};

namespace GUI
{
class ScaleformResourceFile
{
  public:
    virtual ~ScaleformResourceFile();
    virtual void GetFilePath();
    virtual bool IsValid() const;
    virtual void vf0C();
    virtual int Tell();
    virtual __int64 LTell();
};
} // namespace GUI

extern "C" int __cdecl inflateInit_(ZStream *, const char *, int);
// Initializes the decompression stream for the supplied file.

// From src/ThirdParty_Scaleform/0x00914F10_FUN_00914F10.cpp
// FUNCTION: 0x00914F10
void Buffer::FUN_00914F10(RefObject **value, unsigned hash)
{
    FUN_00915360();
    hash &= table->mask;

    ++table->count;
    Table *t = table;
    Value *entry = &t->entries[hash];
    if (entry->unk0 == 0xfffffffe)
    {
        entry->unk0 = 0xffffffff;
        if (*value)
            (*value)->unk8->add(*value);
        entry->unk8 = *value;
        _ReadWriteBarrier();
        entry->unk4 = hash;
        return;
    }
    unsigned freeIndex = hash;
    do
    {
        freeIndex = (freeIndex + 1) & t->mask;
    } while (t->entries[freeIndex].unk0 != 0xfffffffe);
    Value *freeEntry = &t->entries[freeIndex];
    unsigned prev = entry->unk4;
    if (prev == hash)
    {
        if (freeEntry)
            freeEntry->FUN_009869A0(entry);
        if (*value)
            (*value)->unk8->add(*value);
        if (entry->unk8)
            entry->unk8->unk8->release(entry->unk8, 0);
        entry->unk8 = *value;
        _ReadWriteBarrier();
        entry->unk0 = freeIndex;
        entry->unk4 = hash;
    }
    else
    {
        Value *p = &t->entries[prev];
        while (p->unk0 != hash)
        {
            p = &t->entries[p->unk0];
        }
        if (freeEntry)
            freeEntry->FUN_009869A0(entry);
        p->unk0 = freeIndex;
        if (*value)
            (*value)->unk8->add(*value);
        if (entry->unk8)
            entry->unk8->unk8->release(entry->unk8, 0);
        entry->unk8 = *value;
        _ReadWriteBarrier();
        entry->unk4 = hash;
        entry->unk0 = 0xffffffff;
    }
}

// From src/ThirdParty_Scaleform/0x00916B00_FUN_00916B00.cpp
// FUNCTION: 0x00916B00
__int64 GUI::ScaleformResourceFile::LTell()
{
    return Tell();
}

// From src/ThirdParty_Scaleform/0x00916BC0_FUN_00916BC0.cpp
// FUNCTION: 0x00916BC0
SInt64 GZLibFile::LSeek(SInt64 offset, SInt origin)
{
    return Seek(static_cast<SInt>(offset), origin);
}

// From src/ThirdParty_Scaleform/0x00916BE0_FUN_00916BE0.cpp
// FUNCTION: 0x00916BE0
StreamState *StreamState::FUN_00916BE0(GFile *f)
{
    file = 0;
    if (f)
    {
        f->AddRef();
        if (file)
            file->Release();
    }
    file = f;
    compressedStart = f->Tell();
    inflatedPosition = 0;
    ended = 0;
    inflateError = 0;
    zStream.zalloc = 0;
    zStream.zfree = 0;
    zStream.opaque = 0;
    zStream.nextIn = 0;
    zStream.avail_in = 0;
    zStream.next_out = 0;
    zStream.avail_out = 0;
    if (inflateInit_(&zStream, "1.2.3", 0x38))
    {
        inflateError = 1;
        return this;
    }
    historySize = 0;
    historyWriteOffset = 0;
    readPosition = 0;
    return this;
}
