// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/ListenerSlot.h"
#include "Fesl/ConnectionListener.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/DebugImpl.h"
#include "Stub.h"
#include <stddef.h>
#include <string.h>
#include "Fesl/FeslDateTime.h"
#include "Physics/ISimulatable.h" // verified class header (tools/adopt.py)
#include <stdio.h>
#include <string>
#include <xmmintrin.h>
#include <new>
#include "Physics/SphereShapePrototype.h"
#include "Physics/ShapePrototype.h"
#include "Graphics/IMemoryFootprint.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/CountryTable.h"
#include <EASTL/string.h>

void operator delete(void *) throw();

struct RecordData
{
    int text[16];
    int unk40, unk44;
    char unk48;
    char pad1, pad2, pad3;
    void FUN_00431710(int, int);
};
struct CopyRecord
{
    int kind;
    RecordData data;
    CopyRecord *FUN_00433760(const RecordData *);
};
struct Context
{
    virtual void v00();
    virtual void v04(int, CopyRecord *);
    char pad[0x2c];
    int unk30[16];
    int *unk70;
};
__forceinline int *dispatch(Context *c)
{
    return c->unk70 ? c->unk70 : c->unk30;
}
typedef void(__thiscall *Callback)(void *, int);
void __fastcall FUN_00438090(int *self, int, Callback callback, int arg);

typedef void(__thiscall *DispatchFn)(int *, Callback, int);
int FUN_0041E7E0(int, int, int);
__forceinline void invoke(int *p, int code, Callback cb)
{
    ((DispatchFn)FUN_00438090)(p, cb, code);
}
struct FUN_00435730_Class
{
    int unk00;
    Context *context;
    int unk08, unk0c;
    RecordData *record;
    int unk14, unk18;
    void FUN_00434880(Fesl::TxnPacket *, int);
};
// Handles a request result and dispatches it to the context.

typedef void(__thiscall *Callback)(void *, int);

struct Node
{
    virtual void v0();
    virtual void v1(int a, int b);
    char pad4[0x2c];
    char list30[0x40];
    void *ptr70;
};

int FUN_0041E7E0(int a, int b, int c);
struct ListObj
{
    void FUN_00438090(Callback callback, int arg);
};

// Dispatches a message code: zero goes to the node's virtual slot 1, otherwise
// forwards to the listener list.
struct Dispatcher
{
    int unk0;
    Node *node;
    char pad8[0x14];
    int unk1C;
    void Run(Fesl::TxnPacket *s, int);
};

void __fastcall FUN_00434ED0(int **, void *, int *, int *); // 0x00434ED0, the pointer vectors' insert body
// Finds a named record and moves it to a new allocation.

namespace Physics
{
struct MemoryReadStream
{
    const char *vfunction8(const char *);
    void *FUN_0041CE80(unsigned, int);
    void FUN_0041CEC0(void *, int);
};
} // namespace Physics
struct FeslTagHolder
{
    void *data;
    int index;
    int count;
    FeslTagHolder *FUN_00421AE0(void *);
    bool FUN_00421B20(char *, int);
};
struct List;
struct FeslStorage;
struct FeslState
{
    int unk0;
    List *list;
    void FUN_00436160(int);
    void FUN_004361C0(FeslStorage *);
};
#pragma pack(push, 1)
struct FeslStorage
{
    char *begin;
    char *end;
    char *capacity;
    Physics::MemoryReadStream alloc;
};
#pragma pack(pop)
struct FeslContext
{
    char pad[8];
    FeslState *state;
};
struct FeslConnection
{
    void FUN_00438090(void(__thiscall *)(void *, int), int);
    char pad[0x30];
    int callbacks[16];
    int *callbackPtr;
    char pad74[8];
    FeslContext *context;
};
struct FeslResponse
{
    int unk0;
    FeslConnection *connection;
};
void __fastcall FUN_00433890(List **);
void __fastcall FUN_004361C0(List **, int, FeslStorage *);
void *__stdcall FUN_0041CE80(unsigned, int);
void __stdcall FUN_0041CEC0(void *, int);
typedef void(__thiscall *Callback)(void *, int);
void __fastcall FUN_00438090(int *, int, Callback, int);
extern const char DAT_00AE54D0[];
// Reads persona strings and notifies registered callbacks.

struct FeslBuffer
{
    char pad0[4];
    unsigned char *data;
    char pad8[0x400];
    unsigned size;
    char pad40c[4];
    unsigned pos;
    int error;
};
struct FeslReader
{
    char pad0[4];
    FeslBuffer *buffer;
    void FUN_00436C50(int *out);
};
// Reads a big-endian four-byte value and adjusts its sign bias.

struct Fields
{
    int a, b, c, d;
};
struct Source
{
    int a, b, c, d;
    char first[32];
    char second[32];
    Fesl::FeslDateTime date;
    int unk5c[3];
    int unk68;
};
__forceinline void copyString(char *dst, const char *src)
{
    if (!src)
        *dst = 0;
    else
        strncpy(dst, src, 32);
}
class FUN_00437470
{
    int a, b, c, d;
    Fesl::FeslDateTime date;
    int unk1c;
    char second[32], first[32];

  public:
    FUN_00437470(const Source &source);
};
// Copies fields and strings from the source record.

// Copies up to 32 chars into the object at +0x20; null clears its first byte.

class FeslTextOwner
{
  public:
    int pad0[8];
    void SetText(const char *s);
};

char *__cdecl strncpy(char *dst, const char *src, size_t count);

struct FeslData
{
    char pad0[0x18];
    char unk18[0x24];
    char unk3C[0x28];
    int unk64;
    char pad68[0xc];
    bool unk74;
    void FUN_00437580(int, char *);
};

// Splits and parses two strings and an integer from a semicolon-delimited
// value.

// Both standalone headers redeclare types embedded in the sphere header.
namespace shape_header
{
}
namespace footprint_header
{
}

// From src/ThirdParty_Fesl/0x00434880_FUN_00434880.cpp
// FUNCTION: 0x00434880
void FUN_00435730_Class::FUN_00434880(Fesl::TxnPacket *result, int unused)
{
    unk18 = 0;
    unsigned code = result->GetStatus();
    if (!code)
    {
        context->v04(12, 0);
        return;
    }
    if (code == 0xa0 && record->unk48)
    {
        CopyRecord copy;
        copy.FUN_00433760(record);
        context->v04(13, &copy);
        copy.data.FUN_00431710(0, 0);
        return;
    }
    Context *c = context;
    if (code == 0xa0 || code == 0xa3)
        FUN_0041E7E0(0x41434354, 0x45525252, code);
    int *p = dispatch(c);
    ((DispatchFn)FUN_00438090)(p, (Callback)Fesl::ListenerSlot(&Fesl::ConnectionListener::OnPersonaListFailed), code);
}

// From src/ThirdParty_Fesl/0x00434A70_FUN_00434A70.cpp
// FUNCTION: 0x00434A70
void Dispatcher::Run(Fesl::TxnPacket *s, int)
{
    unk1C = 0;
    unsigned int code = s->GetStatus();
    if (code == 0)
    {
        node->v1(0xc, 0);
        return;
    }
    Node *n = node;
    if (code == 0xa0 || code == 0xa3)
        FUN_0041E7E0(0x41434354, 0x45525252, code);
    ((ListObj *)(n->ptr70 ? n->ptr70 : (void *)n->list30))
        ->FUN_00438090((Callback)Fesl::ListenerSlot(&Fesl::ConnectionListener::vf34), code);
}

// From src/ThirdParty_Fesl/0x00435C60_FUN_00435C60.cpp
// FUNCTION: 0x00435C60
void Fesl::CountryTable::vf10(const char *code, int destination)
{
    Entry record;
    unsigned index = 0;
    for (unsigned i = 0; i < GetCount(); ++index, ++i)
    {
        Entry *p = GetAt(i);
        if (strcmp(p->code, code) == 0)
        {
            record = *p;
            break;
        }
    }
    if (index < GetCount())
    {
        // HACK(0x00435C60): eastl's erase written out on the vector's pointers; the exe re-reads begin and end after
        // the bounds check, which eastl::vector::erase does not.
        int **v = reinterpret_cast<int **>(entries); // HACK(0x00435C60)
        if (v && (int)index < v[1] - v[0] && (int)index >= 0)
        {
            int *pos = ((int *volatile *)v)[0] + index; // HACK(0x00435C60)
            int value = *pos;
            int *last = ((int *volatile *)v)[1]; // HACK(0x00435C60)
            if (pos + 1 < last)
                eastl::copy(pos + 1, last, pos);
            --v[1]; // HACK(0x00435C60)
            Fesl::Allocator::GetInstance()->vf08_Free((void *)value, 0);
        }
        if (entries)
        {
            Entry *p = (Entry *)Fesl::Allocator::GetInstance()->vf07_Allocate(0x90, 0);
            int value = (int)p;
            if (p)
                memset(p, 0, 0x90);
            *p = record;
            // HACK(0x00435C60): the vector's insert written out on its three pointers (eastl's insert keeps p out
            // of ebx); the slow path is the shared out-of-line insert body 0x00434ED0.
            int **v = reinterpret_cast<int **>(entries); // HACK(0x00435C60)
            int *pos = v[0] + destination;               // HACK(0x00435C60)
            if (v[1] == v[2] || pos != v[1])             // HACK(0x00435C60)
                FUN_00434ED0(v, pos, pos, &value);       // HACK(0x00435C60)
            else
            {
                int *last = v[1]++; // HACK(0x00435C60)
                if (last)
                    *last = (int)p;
            }
        }
    }
}

// From src/ThirdParty_Fesl/0x00436410_FUN_00436410.cpp
// FUNCTION: 0x00436410
void __fastcall FUN_00436410(FeslResponse *self, int, Fesl::TxnPacket *input, int unused)
{
    FeslTagHolder tags;
    tags.FUN_00421AE0(input);
    FeslState *state = self->connection->context->state;
    unsigned error = input->GetStatus();
    if (error)
    {
        Fesl::Debug::GetInstance()->Printf(0x80, DAT_00AE54D0, error);
        FUN_00433890(&state->list);
    }
    else
    {
        int count = 0;
        int bufferWords[64];
        char *buffer = (char *)bufferWords;
        while (tags.FUN_00421B20(buffer, 256))
            ++count;
        ((FeslState *)&state->list)->FUN_00436160(count);
        tags.index = 0;
        while (tags.FUN_00421B20(buffer, 256))
        {
            Physics::MemoryReadStream temp;
            FeslStorage storage;
            const char *name = temp.vfunction8("EASTL basic_string");
            storage.begin = 0;
            storage.end = 0;
            storage.capacity = 0;
            storage.alloc.vfunction8(name);
            char *finish = buffer + strlen(buffer);
            unsigned length = finish - buffer;
            unsigned n = length + 1;
            if (n > 1)
            {
                storage.end = (char *)storage.alloc.FUN_0041CE80(n, 0);
                storage.capacity = storage.end + n;
            }
            else
            {
                storage.end = reinterpret_cast<char *>(&eastl::gEmptyString);
                storage.capacity = (reinterpret_cast<char *>(&eastl::gEmptyString) + 1);
            }
            storage.begin = storage.end;
            char *dst = storage.begin;
            memmove(dst, buffer, length);
            storage.end = finish + (dst - buffer);
            *storage.end = 0;
            ((FeslState *)&state->list)->FUN_004361C0(&storage);
            if (storage.capacity - storage.begin > 1 && storage.begin)
                storage.alloc.FUN_0041CEC0(storage.begin, storage.capacity - storage.begin);
        }
    }
    int *callbacks = self->connection->callbackPtr;
    if (!callbacks)
        callbacks = self->connection->callbacks;
    ((FeslConnection *)callbacks)
        ->FUN_00438090((Callback)Fesl::ListenerSlot(&Fesl::ConnectionListener::OnPersonaListReceived), (int)state);
}

// From src/ThirdParty_Fesl/0x00436C50_FUN_00436C50.cpp
// FUNCTION: 0x00436C50
void FeslReader::FUN_00436C50(int *out)
{
    __int64 value = 0;
    FeslBuffer *b = buffer;
    if (*(volatile unsigned *)&b->pos + 4 > b->size)
        b->error = -1004;
    else
    {
        unsigned char *data = b->data;
        if (!b->error)
        {
            value = (__int64)data[b->pos++] << 24;
            value |= (__int64)data[b->pos++] << 16;
            value |= (__int64)data[b->pos++] << 8;
            value |= (__int64)data[b->pos++];
        }
    }
    if ((unsigned __int64)value >= 0x80000000ui64)
    {
        *out = (int)(value - 0x80000000ui64);
        return;
    }
    *out = (int)(value + 0x80000000ui64);
}

// From src/ThirdParty_Fesl/0x00437190_FUN_00437190.cpp
// FUNCTION: 0x00437190
Physics::ISimulatable *Physics::ISimulatable::DeletingDestructor(unsigned char flags)
{
    this->ISimulatable::~ISimulatable();
    if (flags & 1)
    {
        operator delete(this);
    }
    return this;
}

// From src/ThirdParty_Fesl/0x00437470_FUN_00437470.cpp
// FUNCTION: 0x00437470
FUN_00437470::FUN_00437470(const Source &source) : a(0), b(0), c(0)
{
    *(Fields *)&a = *(const Fields *)&source.a;
    date = source.date;
    unk1c = source.unk68;
    copyString(second, source.second);
    copyString(first, source.first);
}

// From src/ThirdParty_Fesl/0x00437560_FUN_00437560.cpp
// FUNCTION: 0x00437560
void FeslTextOwner::SetText(const char *s)
{
    char *dst = (char *)((int)this + 0x20);
    if (s == 0)
    {
        *dst = '\0';
        return;
    }
    strncpy(dst, s, 0x20);
}

// From src/ThirdParty_Fesl/0x00437580_FUN_00437580.cpp
// FUNCTION: 0x00437580
void FeslData::FUN_00437580(int type, char *value)
{
    if (type == 2 || type == 3)
    {
        char *p = strstr(value, ";");
        *p = 0;
        sscanf(value, "%32s", unk3C);
        char *q = strstr(p + 1, ";");
        *q = 0;
        sscanf(p + 1, "%32s", unk18);
        sscanf(q + 1, "%d", &unk64);
        unk74 = true;
    }
}

// From src/ThirdParty_Fesl/0x00437600_FUN_00437600.cpp
// FUNCTION: 0x00437600
Physics::SphereShapePrototype *Physics::SphereShapePrototype::ScalarDelete(unsigned int flags)
{
    this->SphereShapePrototype::~SphereShapePrototype();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

const char DAT_00AE54D0[] = "ConnMgr: Error enumerating Personas (%d)\n";
