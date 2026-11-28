#include <intrin.h>
#include <string.h>
#include "CameraRig.h"
#include "ErrorQueue.h"

#pragma intrinsic(_ReadWriteBarrier)

struct FeslObject
{
    char pad0[0x1c];
    int unk1C, unk20, unk24, unk28;
};

struct FeslEntry
{
    int identifier, unk4;
    FeslCallback callback;
    char pad20[0x1c];
    char payload[16];
    unsigned size, unk50, unk54;
    int unk58;
};

struct Logger
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void __cdecl Log(int level, const char *format, ...);
};

extern Logger *DAT_00C1D9E8;
extern int DAT_00C1D9E4;

struct FeslService
{
    virtual void vf00();
    virtual int vf04();
};

struct FeslTransport
{
    virtual void vf00();
    virtual void vf04(FeslObject *, int identifier);
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual int vf14(int, FeslObject *);
    virtual int vf18(FeslObject *, int, int);
};

struct FeslFactory;
typedef int(__thiscall *FactoryMethod)(FeslFactory *, FeslObject *, int);

struct FeslFactoryMethods
{
    void *unk0[9];
    FactoryMethod vf24;
};

FeslFactory *FUN_00425C00();

struct TransactorImpl
{
    virtual ~TransactorImpl() throw();
    virtual void vf04(void *, void *, unsigned);
    virtual void vf08(void *, const void *, unsigned, int);
    virtual int vf0C(FeslObject *);
    virtual void vf10(void *, unsigned, unsigned, int);
    virtual int vf14(void *);
    virtual void vf18(const void *, const void *, unsigned);
    virtual void vf1C(const void *, unsigned, unsigned);
    virtual void vf20(unsigned);
    virtual void Nonblock(FeslObject *, const FeslCallback *, const void *, unsigned, int);

    FeslEntry *FUN_0042FC80();
    void FUN_004209F0(FeslEntry *, unsigned delay);
    int FUN_0042FB90(FeslObject *, const char *);

    char pad4[0x1c];
    int submittedTransactionCount;
    FeslObject *unk24;
    FeslTransport *transactionTransport;
    char pad2C[0x3394];
    FeslService *unk33C0;
    char pad33C4[0x10];
    ErrorQueue errors;
};

struct FeslInner
{
    virtual void vf0();
    virtual void Notify(int a, int b);
    char pad[0x126];
    bool flag;
};

struct FeslOuter
{
    int unk0;
    FeslInner *inner;
    void Run();
};

// Sets a flag on the inner object and calls its virtual slot 1 with (7, 0).

void *__fastcall FUN_004311F0(char *, void *, const char *);
__forceinline void initialize(char *data, void *reg, const char *text)
{
    *(int *)data = 2;
    data[4] = 0;
    data[0x84] = 0;
    data[0xa4] = 0;
    data[0x4a4] = 0;
    FUN_004311F0(data, reg, text);
}
// Initializes the object and copies its text argument.

typedef struct
{
    int unk0, unk4;
    char unk8[0x400];
    char unk408[0x40];
    char unk448, unk449;
    char unk44A[16];
    void *FUN_00432220(const void *input);
} Record;

// Copies the record fields and its two bounded strings.

struct Buffer
{
    char data[0x440];
    char *Copy(const char *source);
};
char *__cdecl strncpy(char *dst, const char *src, unsigned int count);
struct FUN_004322F0_Object
{
    int unk0;
    int unk4;
    Buffer buffer;
    char unk448;
    char unk449;
    char unk44A[0x10];
    FUN_004322F0_Object *FUN_004322F0(char *arg1, int arg2, int arg3, char *arg4);
};

struct FeslBuffer
{
    char data[0x3f];
    char unk3F;
    int unk40;
    int unk44;
    char unk48;

    void FUN_00431710(int a, int b);
    void *Set(const char *text, char flag, int a, int b);
};

namespace DirtySDK
{
void NetConnIdle();
}
// Runs network idle processing and invokes two virtual callbacks.

typedef struct
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
} Callback;
typedef struct
{
    char pad0[0x8ac];
    char unk8AC[0x80];
} Data;
typedef struct
{
    char pad0[0x24];
    Callback *unk24;
    char pad28[0x54];
    Data *unk7C;
} Context;
typedef struct
{
    void FUN_00432440(const char *);
    int unk0;
    Context *unk4;
} Object;
// Sets a string on the connected context and notifies its callback.

void __stdcall FUN_0041CEC0(void *, int);
// The original passes the vector allocator in ECX; this shared free routine
// ignores that receiver and consumes only the two stack arguments.
typedef void(__thiscall *DeallocateCall)(int *, void *, int);
struct FeslArray
{
    void **first;
    void **last;
    void **end;
    int allocator;
};

#include "Fesl/Allocator.h"
#pragma intrinsic(_ReadWriteBarrier)
struct FeslAlloc
{
    void FUN_0041CEC0(void *p, int n) throw();
    int unk0;
    int *inlineBuf;
    char pad8[0x28];
    __forceinline void Free(int *p, int *end)
    {
        if (p != inlineBuf)
            FUN_0041CEC0(p, (end - p) * 4);
    }
};

struct FeslVec
{
    int *volatile first;
    int *last;
    int *end;
    FeslAlloc alloc;

    __forceinline void Release()
    {
        int *p = first;
        last = p;
        if (p)
            alloc.Free(p, end);
    }
    virtual ~FeslVec()
    {
        _ReadWriteBarrier();
        Release();
    }
};

struct Inner
{
    char pad[0x70];
    int flag;
};

namespace Fesl
{
struct FeslDate
{
    int a, b;
    virtual ~FeslDate()
    {
    }
};

} // namespace Fesl
struct FeslBase
{
    Inner *inner;
    virtual void f() = 0;
    virtual ~FeslBase()
    {
    }
};

struct FeslDate : FeslBase
{
    FeslVec v1;
    FeslVec v2;
    Fesl::FeslDate x1;
    Fesl::FeslDate x2;
    virtual void f();
    virtual ~FeslDate();
};

// From src/ThirdParty_Fesl/0x00430840_TransactorImpl_Nonblock.cpp
// FUNCTION: 0x00430840
void TransactorImpl::Nonblock(FeslObject *obj, const FeslCallback *callback, const void *payload, unsigned size,
                              int delay)
{
    if (!callback->prefix.dispatchThunk && !callback->prefix.callbackFunction)
    {
        vf0C(obj);
        return;
    }

    volatile unsigned length = size;
    if (size > 16)
    {
        length = 16;
        DAT_00C1D9E8->Log(0,
                          "TransactorImpl::Nonblock exceeded max payload size, "
                          "payload truncated from %d down to %d bytes\n",
                          size, 16);
    }
    if (obj->unk20)
    {
        errors.AddNewErrorCase(-0x67, *callback, payload, length);
        return;
    }

    int owner = obj->unk28;
    if (owner != unk33C0->vf04())
    {
        errors.AddNewErrorCase(-0x69, *callback, payload, length);
    }
    else
    {
        FeslEntry *entry = FUN_0042FC80();
        FUN_004209F0(entry, delay);
        entry->callback = *callback;
        entry->size = length;
        memcpy(entry->payload, payload, entry->size);
        entry->unk4 = 1;

        transactionTransport->vf04(obj, entry->identifier);
        obj->unk24 = entry->identifier;
        obj->unk1C = transactionTransport->vf18(obj, 1, 0);

        FeslFactory *factory = FUN_00425C00();
        // Select the dispatch slot before the transport call supplies its argument.
        const FeslFactoryMethods *methods = *reinterpret_cast<FeslFactoryMethods **>(factory);
        const FactoryMethod &submit = methods->vf24;
        entry->unk58 = submit(factory, obj, transactionTransport->vf14(DAT_00C1D9E4, obj));
        if (!entry->unk58)
        {
            if (FUN_0042FB90(obj, "->N"))
                errors.AddNewErrorCase(-0x6f, *callback, payload, length);
        }
        else
        {
            ++submittedTransactionCount;
            return;
        }
    }
    _ReadWriteBarrier();
}

// From src/ThirdParty_Fesl/0x00431ED0_FUN_00431ED0.cpp
// FUNCTION: 0x00431ED0
void FeslOuter::Run()
{
    inner->flag = true;
    inner->Notify(7, 0);
}

// From src/ThirdParty_Fesl/0x004321C0_FUN_004321C0.cpp
// FUNCTION: 0x004321C0
void *__fastcall FUN_004321C0(char *self, void *reg, int a, const char *b, unsigned char c, int d)
{
    *(int *)self = 4;
    initialize(self + 4, reg, b);
    int last = *(volatile int *)&d;
    int first = a;
    unsigned char flag = c;
    *(volatile int *)(self + 0x4b8) = last;
    *(volatile char *)(self + 0x4b0) = 0;
    *(volatile int *)(self + 0x4ac) = first;
    *(volatile char *)(self + 0x4b4) = flag;
    return self;
}

// From src/ThirdParty_Fesl/0x00432220_FUN_00432220.cpp
// FUNCTION: 0x00432220
void *Record::FUN_00432220(const void *input)
{
    const Record &other = *(const Record *)input;
    unk0 = other.unk0;
    unk4 = other.unk4;
    const char *src = other.unk8;
    char *dst = unk8;
    if (!src)
        *dst = 0;
    else
        strncpy(dst, src, 0x400);
    src += 0x400;
    dst += 0x400;
    if (!src)
        *dst = 0;
    else
        strncpy(dst, src, 0x40);
    unk448 = other.unk448;
    unk449 = other.unk449;
    for (int i = 0; i < 16; ++i)
        unk44A[i] = other.unk44A[i];
    return this;
}

// From src/ThirdParty_Fesl/0x004322F0_FUN_004322F0.cpp
// FUNCTION: 0x004322F0
FUN_004322F0_Object *FUN_004322F0_Object::FUN_004322F0(char *arg1, int arg2, int arg3, char *arg4)
{
    unk0 = arg2;
    unk4 = arg3;
    char *p = buffer.data;
    p[0] = 0;
    p[0x400] = 0;
    unk448 = 0;
    unk449 = 0;
    if (arg4)
        buffer.Copy(arg4);
    char *dst = unk44A;
    *dst = 0;
    if (!arg1)
    {
        *dst = (char)arg1;
        return this;
    }
    strncpy(dst, arg1, 0x10);
    return this;
}

// From src/ThirdParty_Fesl/0x00432360_FUN_00432360.cpp
// FUNCTION: 0x00432360
void *FeslBuffer::Set(const char *text, char flag, int a, int b)
{
    unk48 = flag;
    unk40 = 0;
    unk44 = 0;
    if (text != 0)
    {
        strncpy(data, text, 0x3f);
        unk3F = 0;
    }
    FUN_00431710(a, b);
    return this;
}

// From src/ThirdParty_Fesl/0x004323B0_FUN_004323B0.cpp
// FUNCTION: 0x004323B0
bool CameraRig::IsPositionBlending()
{
    return HasBehaviour(0, 0);
}

// From src/ThirdParty_Fesl/0x004323C0_FUN_004323C0.cpp
// FUNCTION: 0x004323C0
void __fastcall FUN_004323C0(void *object)
{
    void *state = *(void **)((char *)object + 4);
    if (state)
    {
        if (!(*((unsigned char *)state + 0x12c) & 2))
            DirtySDK::NetConnIdle();
        void *callback = *(void **)((char *)*(void **)((char *)object + 4) + 0x24);
        if (callback)
            (*(void(__fastcall ***)(void *))callback)[3](callback);
    }
    (*(void(__fastcall ***)(void *))object)[40](object);
}

// From src/ThirdParty_Fesl/0x00432440_FUN_00432440.cpp
// FUNCTION: 0x00432440
void Object::FUN_00432440(const char *value)
{
    if (unk4)
    {
        char *dst = unk4->unk7C->unk8AC;
        if (!value)
        {
            *dst = 0;
        }
        else
        {
            strncpy(dst, value, 0x80);
        }
        unk4->unk24->f6();
    }
}

// From src/ThirdParty_Fesl/0x004324B0_FUN_004324B0.cpp
// FUNCTION: 0x004324B0
void __fastcall FUN_004324B0(int *p)
{
    int *inner = (int *)p[1];
    if (inner)
    {
        int *object = (int *)inner[9];
        typedef void(__thiscall * Method)(int *);
        (*(Method **)object)[9](object);
    }
}

// From src/ThirdParty_Fesl/0x00432570_FUN_00432570.cpp
// FUNCTION: 0x00432570
void __fastcall FUN_00432570(int *self)
{
    int *p = (int *)self[1];
    if (p)
    {
        int *object = (int *)p[9];
        ((void(__fastcall *)(int *))(*(int **)object)[12])(object);
    }
}

// From src/ThirdParty_Fesl/0x004325C0_FUN_004325C0.cpp
// FUNCTION: 0x004325C0
void __fastcall FUN_004325C0(void **self, void *, int arg)
{
    if (self[1])
    {
        void *object = ((void **)self[1])[0x24 / 4];
        typedef void(__thiscall * Method)(void *, int, int, int, int);
        ((Method)(*(void ***)object)[0x38 / 4])(object, 0, 0, arg, 0);
    }
}

// From src/ThirdParty_Fesl/0x00433800_FUN_00433800.cpp
// Frees each element, its backing array, and the array object.
// FUNCTION: 0x00433800
void __fastcall FUN_00433800(FeslArray **array)
{
    if (*array)
    {
        for (void **p = (*array)->first, **end = (*array)->last; p != end; ++p)
            Fesl::Allocator::GetInstance()->vf08_Free(*p, 0);
        void **first = (*array)->first;
        if (first)
            reinterpret_cast<DeallocateCall>(FUN_0041CEC0)(&(*array)->allocator, first,
                                                           ((*array)->end - (*array)->first) * 4);
        Fesl::Allocator::GetInstance()->vf08_Free(*array, 0);
        *array = 0;
    }
}

// From src/ThirdParty_Fesl/0x004339F0_FUN_004339F0.cpp
// Clears the owner link and destroys two buffers and two date members.
// FUNCTION: 0x004339F0
FeslDate::~FeslDate()
{
    if (inner)
        inner->flag = 0;
}
