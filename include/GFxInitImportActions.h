#pragma once
#include "GFxResource.h"
#include <stddef.h>
class GASExecuteTag {
public:
    virtual ~GASExecuteTag() {}
    virtual void FUN_00918700(int*);
    virtual void FUN_009100C0(void*, int);
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vfunction9(unsigned*);
};
struct GFxLoadProcess;

class GFxInitImportActions : public GASExecuteTag {
public:
    virtual void FUN_00918700(int*);
    virtual void vf1C();
    static __forceinline void* operator new(size_t, void* mem) throw() { return mem; }
    static __forceinline void operator delete(void*, void*) throw() {}
    unsigned index;
    GFxInitImportActions() throw() : index(0) {}
    void FUN_00917F50(int*, int, int);
    static void __stdcall FUN_00912FD0(GFxLoadProcess*, int*);
};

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

