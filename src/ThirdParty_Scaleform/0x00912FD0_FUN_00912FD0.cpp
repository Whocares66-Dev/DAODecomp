#include "GFxResource.h"
#include <stddef.h>

struct GMemory {
    static void __stdcall Free(void*);
};

struct FUN_00917220 {
    unsigned char* current;
    unsigned remaining;
    void* FUN_00917640(unsigned);

    __forceinline void* Allocate(unsigned bytes)
    {
        if (remaining >= bytes) {
            unsigned char* result = current;
            current += bytes;
            remaining -= bytes;
            return result;
        }
        return FUN_00917640(bytes);
    }
};

struct ResourceId {
    unsigned value;
    ResourceId(unsigned v) : value(v) {}
    ResourceId(const ResourceId& other) : value(other.value) {}
};

struct ResourceHandle {
    int kind;
    union {
        GFxResource* resource;
        unsigned index;
    };

    __forceinline void Release()
    {
        if (kind == 0 && resource)
            resource->Release();
    }
};

class GFxMovieDataDef {
public:
    struct LoadTaskData {
        char pad0[0x10];
        FUN_00917220 pool;
        char pad18[0x5c];
        unsigned unk74;
        ResourceHandle FUN_0091BC00(ResourceId);
    };
};

struct RCNode;
struct RCPtr {
    RCNode* p;
    void FUN_0090F6E0(const char*);
};

struct Elem;
struct ElemArray {
    Elem* data;
    int size;
    unsigned unk8;
    void Push(const char*, int, int);
};

struct Block {
    ElemArray entries;
    RCPtr sourceUrl;
    unsigned unk10;
    unsigned index;
    Block* next;
};

class GFxStream {
public:
    int pad0[5];
    char unk14, unk15;
    char pad16[0x12];
    int pos, size, offset;
    unsigned char* buffer;

    bool FUN_00915C40(int);
    char* FUN_009169A0();

    __forceinline unsigned short ReadBuffered16()
    {
        int available = size - pos;
        if (available < 2)
            FUN_00915C40(2);
        int start = pos;
        unsigned short value = (unsigned short)(buffer[start] | (buffer[start + 1] << 8));
        pos = start + 2;
        return value;
    }

    __forceinline unsigned short Read16()
    {
        unk15 = 0;
        return ReadBuffered16();
    }
};

class GFxInitImportActions {
public:
    virtual void FUN_009102D0();

    static __forceinline void* operator new(size_t, void* mem) throw() { return mem; }
    static __forceinline void operator delete(void*, void*) throw() {}
    unsigned index;
    GFxInitImportActions() throw() : index(0) {}
};

template<class T> struct GArrayDataBase {
    T* data;
    unsigned size;
    unsigned capacity;
    void Resize(unsigned);
    __forceinline void Push(T item)
    {
        unsigned n = size + 1;
        Resize(n);
        data[n - 1] = item;
    }
};

struct GFxLoadProcess {
    char pad0[0x1c];
    char log[12];
    GFxMovieDataDef::LoadTaskData* allocator;
    int unk2c;
    GFxStream stream;
    char padAfterStream[0x304 - 0x30 - sizeof(GFxStream)];
    GArrayDataBase<GFxInitImportActions*> actions;
    GFxStream* alternate;

    __forceinline GFxStream* GetStream()
    {
        return alternate ? alternate : &stream;
    }

    void FUN_0091ECC0(Block*);
};

Block* __fastcall FUN_00912F70(GFxLoadProcess*);
void FUN_009105E0(char*, const char*, ...);

// Reads imported assets and registers their initialization action.
// FUNCTION: 0x00912FD0
void __stdcall FUN_00912FD0(GFxLoadProcess* context, int* tag)
{
    GFxStream* stream = context->GetStream();
    char* url = stream->FUN_009169A0();
    int count = stream->Read16();
    const char* format = *tag != 0x47 ? "  importAssets: SourceUrl = %s, count = %d\n"
                                      : "  importAssets2: SourceUrl = %s, count = %d\n";
    FUN_009105E0(context->log, format, url, count);
    if (*tag == 0x47)
        context->GetStream()->Read16();

    Block* block = FUN_00912F70(context);
    block->unk10 = context->allocator->unk74;
    block->sourceUrl.FUN_0090F6E0(url);
    if (count > 0) {
        int remaining = count;
        stream->unk15 = 0;
        for (;;) {
            unsigned short id = stream->ReadBuffered16();
            char* name = stream->FUN_009169A0();
            FUN_009105E0(context->log, "  import: id = %d, name = %s\n", id, name);
            ResourceId key(id);
            ResourceHandle h = context->allocator->FUN_0091BC00(key);
            block->entries.Push(name, id, h.index);
            GMemory::Free(name);
            h.Release();
            if (--remaining == 0)
                break;
            stream->unk15 = 0;
        }
    }

    context->FUN_0091ECC0(block);
    GMemory::Free(url);
    void* mem = context->allocator->pool.Allocate(sizeof(GFxInitImportActions));
    GFxInitImportActions* action = 0;
    if (mem)
        action = new (mem) GFxInitImportActions;
    action->index = block->index;
    context->actions.Push(action);
}
