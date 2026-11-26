#include <windows.h>
#include "GFxLoadStates.h"  // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFile.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)
#include "dao_vc8_intrin.h"
#include "GRenderer.h"  // verified class header (tools/adopt.py)
#include "gfx/GMatrix2D.h"

typedef void (__thiscall *SeekFn)(void*, int, int);
int __cdecl inflateReset(void*);

struct Data { unsigned length, capacity; volatile LONG refs; };
struct Object { Data* data; Object* FUN_0090F2A0(const char*); };
int** __fastcall FUN_0090F280(int**);
int __cdecl FUN_009145A0(GFxLoadStates*, void*, unsigned, int);
__forceinline void releaseData(Data* p) { if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0) GMemory::Free(p); }
// Creates load states and loads from a reference-counted string.

struct Buffer {
    unsigned* data;
    void FUN_00915200(int value);
    void FUN_00915360();
};

// Allocates an initial buffer or grows it when usage is high.

struct Obj {
    char pad[0x10];
    int id;
};

struct Ent {
    int next;
    int key;
    Obj* obj;
};

struct Table {
    char* data;
    int Find(Obj** p, int key);
};

typedef unsigned char Byte;

struct z_stream_s {
    Byte* next_in;
    unsigned avail_in;
    unsigned long total_in;
    Byte* next_out;
    unsigned avail_out;
    unsigned long total_out;
    char* msg;
    struct internal_state* state;
    void* (__cdecl *zalloc)(void*, unsigned, unsigned);
    void (__cdecl *zfree)(void*, void*);
    void* opaque;
    int data_type;
    unsigned long adler;
    unsigned long reserved;
};

extern "C" int __cdecl inflate(z_stream_s*, int);

struct StreamState {
    GFile* file;
    z_stream_s stream;
    int compressedStart;
    int position;
    bool ended;
    int error;
    int unk4C, unk50, unk54;
    Byte history[0x400];
    Byte buffer[0x1000];

    __forceinline int ReadChunks(int);
    int FUN_00916CD0(Byte*, int);
};

__forceinline int StreamState::ReadChunks(int size) {
    for (;;) {
        if (!stream.avail_in) {
            int n = reinterpret_cast<int (__thiscall **)(GFile*, void*, int)>(*reinterpret_cast<void***>(file))[10](file, buffer, sizeof(buffer));
            if (!n)
                break;
            stream.next_in = buffer;
            stream.avail_in = n;
        }
        int result = inflate(&stream, 2);
        if (result == 1) {
            int count = size - stream.avail_out;
            position += count;
            ended = true;
            return count;
        }
        if (result != 0) {
            error = 1;
            break;
        }
        if (!stream.avail_out)
            break;
    }
    int count = size - stream.avail_out;
    position += count;
    return count;
}

// Inflates into the destination, refilling the compressed input from the wrapped file.

void* __stdcall Alloc(unsigned int size);
void* __cdecl memcpy(void* dst, const void* src, size_t count);
class FUN_00917380_owner {
public:
    char pad[0x68];
    void* data;
    unsigned int size;
    void FUN_00917380(const void* src, unsigned int size);
};

typedef struct {
    virtual void unused();
    virtual void invoke(int, int, int*);
} Interface;

// Calls the object's second virtual function with the remaining arguments.

struct RCPtr { void* p; void Assign(const RCPtr& other); };
struct Source { RCPtr* first; int* pair; };
struct ResourcePair { RCPtr base; int* unk4; GFxResource* unk8; void FUN_009174D0(const Source& other); };
// Copies the pointer and ref-counted resource pair from another holder.

struct RefCounted { int unk0; int unk4; LONG unk8; };
struct Result { int unk0; RefCounted* unk4; RefCounted* unk8; };

// Copies two references and increments their reference counts.

#pragma intrinsic(_WriteBarrier, _ReadWriteBarrier)

struct ResourceId { unsigned value; };

struct ReleaseObject;
struct ReleaseVtbl {
    void* unk00;
    void (__fastcall *release)(ReleaseObject*, int);
};

struct ReleaseObject {
    void* unk00[2];
    ReleaseVtbl* vtable;
};

struct PositionInfo {
    GRenderer::Cxform colorTransform;
    GMatrix2D matrix;
    volatile unsigned unk38;
    volatile float ratio;
    volatile unsigned depth;
    volatile ResourceId resourceId;
    volatile unsigned short clipDepth;
    volatile bool matrixFlag, colorFlag;
    ReleaseObject* volatile ref;

    PositionInfo* FUN_009175B0(ResourceId, unsigned, bool, const GRenderer::Cxform&,
                               bool, const GMatrix2D*, float, unsigned short, unsigned);
};

// Copies the display object's transforms and placement fields, then clears its reference.

struct Value { int pad[14]; unsigned char flag; };
struct Owner { int pad[9]; Value* value; };

// From src/ThirdParty_Scaleform/0x00915070_FUN_00915070.cpp
// FUNCTION: 0x00915070
int __fastcall FUN_00915070(void* self, void*, const char* name, unsigned flags) {
 GFxLoadStates* p = (GFxLoadStates*)GMemory::Alloc(0x54);
 if (p) { GRefCountBaseImpl::InitNewRefCountMem(p); p = ::new(p) GFxLoadStates((GFxLoaderImpl*)self, 0, 0); } else p = 0;
 if (flags & 0x40) p->unk44 = 1;
 if (!p->unk38.p) { ((Ref*)p)->vt->release(p, 0); return 0; }
 struct { int zero; Object s; int* q; } local;
 local.zero = 0;
 local.s.FUN_0090F2A0(name);
 FUN_0090F280(&local.q);
 int result = FUN_009145A0(p, &local.zero, flags, 0);
 releaseData((Data*)local.q);
 releaseData(local.s.data);
 ((Ref*)p)->vt->release(p, 0);
 return result;
}

// From src/ThirdParty_Scaleform/0x00915360_FUN_00915360.cpp
// FUNCTION: 0x00915360
void Buffer::FUN_00915360() {
    unsigned* p = data;
    if (p == 0) {
        FUN_00915200(8);
        return;
    }
    if (p[0] * 5U > p[1] * 4U + 4U) {
        FUN_00915200(((volatile unsigned*)p)[1] * 2 + 2);
    }
}

// From src/ThirdParty_Scaleform/0x00915440_FUN_00915440.cpp
// FUNCTION: 0x00915440
int Table::Find(Obj** p, int key) {
    int idx = key;
    Ent* e = (Ent*)(this->data + 8 + key * 3 * 4);
    if (e->next == -2 || e->key != key) {
        return -1;
    }
    for (;;) {
        if (e->key == key && e->obj->id == (*p)->id) {
            return idx;
        }
        idx = e->next;
        if (idx == -1) {
            return -1;
        }
        e = (Ent*)(this->data + 8 + idx * 3 * 4);
    }
}

// From src/ThirdParty_Scaleform/0x00916C70_FUN_00916C70.cpp
// FUNCTION: 0x00916C70
void __fastcall FUN_00916C70(void* object) {
    int* p = (int*)object;
    p[18] = 0;
    *((char*)object + 0x44) = 0;
    if (inflateReset(p + 1)) { p[18] = 1; return; }
    p[1] = 0; p[2] = 0; p[4] = 0; p[5] = 0;
    void* file = (void*)p[0];
    ((SeekFn)(*(void***)file)[14])(file, p[15], 0);
    p[16] = 0; p[21] = 0; p[20] = 0; p[19] = 0;
}

// From src/ThirdParty_Scaleform/0x00916CD0_FUN_00916CD0.cpp
// FUNCTION: 0x00916CD0
int StreamState::FUN_00916CD0(Byte* out, int size) {
    if (error)
        return 0;

    stream.next_out = out;
    stream.avail_out = size;
    return ReadChunks(size);
}

// From src/ThirdParty_Scaleform/0x009171E0_FUN_009171E0.cpp
// FUNCTION: 0x009171E0
unsigned* __fastcall FUN_009171E0(unsigned* p)
{
    p[2] = 0;
    p[0] = 0;
    p[1] = 0;
    return p;
}

// From src/ThirdParty_Scaleform/0x00917380_FUN_00917380.cpp
// FUNCTION: 0x00917380
void FUN_00917380_owner::FUN_00917380(const void* src, unsigned int size) {
    void* dst = Alloc(size);
    data = dst;
    if (dst) {
        this->size = size;
        memcpy(dst, src, size);
    }
}

// From src/ThirdParty_Scaleform/0x00917490_FUN_00917490.cpp
// FUNCTION: 0x00917490
void FUN_00917490(char* p, int value, int arg)
{
    Interface* object = p ? (Interface*)(p - 0x14) : 0;
    object->invoke(0x11, value, &arg);
}

// From src/ThirdParty_Scaleform/0x009174D0_FUN_009174D0.cpp
// FUNCTION: 0x009174D0
void ResourcePair::FUN_009174D0(const Source& other)
{
    base.Assign(*other.first);
    int* p = other.pair;
    if (*p == 0 && p[1] != 0)
        ((GFxResource*)p[1])->AddRef();
    if (unk4 == 0 && unk8 != 0)
        unk8->Release();
    unk4 = (int*)p[0];
    unk8 = (GFxResource*)p[1];
}

// From src/ThirdParty_Scaleform/0x00917570_FUN_00917570.cpp
// FUNCTION: 0x00917570
Result* __fastcall FUN_00917570(Result* self, void*, int value, RefCounted** first, RefCounted** second)
{
    self->unk0 = value;
    self->unk4 = *first;
    InterlockedExchangeAdd(&self->unk4->unk8, 1);
    self->unk8 = *second;
    InterlockedExchangeAdd(&self->unk8->unk8, 1);
    return self;
}

// From src/ThirdParty_Scaleform/0x009175B0_FUN_009175B0.cpp
// FUNCTION: 0x009175B0
PositionInfo* PositionInfo::FUN_009175B0(volatile ResourceId id, volatile unsigned newDepth,
                                         volatile bool hasColor, const GRenderer::Cxform& color,
                                         volatile bool hasMatrix, const GMatrix2D* volatile transform,
                                         float newRatio, volatile unsigned short newClipDepth,
                                         volatile unsigned field38) {
    const GMatrix2D* source = transform;
    union {
        bool color;
        unsigned short clipDepth;
        unsigned word;
    } placement;
    placement.color = hasColor;

    colorTransform = color;
    for (int j = 0; j < 5; ++j) {
        matrix.M_[0][j] = source->M_[0][j];
    }
    const float* __restrict lastComponent = &source->M_[1][2];
    bool matrixPresent = hasMatrix;
    static_cast<volatile GMatrix2D&>(matrix).M_[1][2] = *lastComponent;
    _WriteBarrier();

    unsigned idValue = id.value;
    ref = 0;
    matrixFlag = matrixPresent;
    unsigned depthValue = newDepth;
    ratio = newRatio;
    colorFlag = placement.color;
    placement.clipDepth = newClipDepth;
    depth = depthValue;
    resourceId.value = idValue;
    unsigned value38 = field38;
    clipDepth = placement.clipDepth;
    unk38 = value38;

    _ReadWriteBarrier();
    ReleaseObject* previous = ref;
    if (previous) {
        previous->vtable->release(previous, 0);
    }
    ref = 0;
    return this;
}

// From src/ThirdParty_Scaleform/0x00917C60_FUN_00917C60.cpp
// FUNCTION: 0x00917C60
void __fastcall FUN_00917C60(Owner* self) {
    self->value->flag = 1;
}
