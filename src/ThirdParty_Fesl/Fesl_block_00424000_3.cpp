#include <stdlib.h>
#include <stddef.h>
#include "Fesl/Allocator.h"

struct FeslUnknown
{
    int pad0[20];
    float unk50;
    void Set(float value);
};

extern "C" int printf(const char *, ...);

extern Fesl::Allocator *DAT_00C1D9E0;
struct FeslObjBase
{
    virtual void f0();
    int a, b;
    FeslObjBase() : a(0), b(0)
    {
    }
};
struct FeslObj : FeslObjBase
{
    virtual void f0();
};
struct Holder
{
    void FUN_0041F530(FeslObj *o);
    void FUN_004242D0();
};
static __forceinline void *FeslAlloc(int n)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        return DAT_00C1D9E0->vf07_Allocate(n, 0);
    return malloc(n);
}
inline void *operator new(size_t, void *p)
{
    return p;
}
// Allocates and initializes an object before passing it to the receiving
// object.

struct FeslObject2
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual unsigned f12();
};
struct FeslObject1
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual FeslObject2 *f5();
};
extern FeslObject1 *DAT_00C1DA08;
struct FeslBlockList
{
    void FUN_0041FA20(size_t);
};
struct Node
{
    int size;
    int used;
    Node *next;
};
namespace DirtySDK
{
int __cdecl TagFieldSetNumber(void *, int, unsigned, unsigned);
}
struct FeslObject
{
    char pad0[0xc];
    void *unkC;
    int unk10;
    int unk14;
    char pad18[8];
    int unk20;
    char pad24[12];
    int unk30;
    Node *unk34;
    int unk38;
    int FUN_004244D0(unsigned, unsigned);
    void FUN_00424580(unsigned, unsigned);
};
// Writes a number to the current block, growing it if needed.

struct FUN_00424FC0_Type
{
    int unk00, unk04, unk08, unk0C, unk10, unk14, unk18, unk1C, unk20, unk24, unk28;
};
class FUN_00424FC0_Class
{
  public:
    FUN_00424FC0_Type *FUN_004209A0(int *value);
    FUN_00424FC0_Type *FUN_00420960();
    void FUN_00424FC0(int *param1, int *param2, int param3);
};
// Copies two packed records into a record, allocating one when needed.

struct FeslData
{
    char pad[0x40];
    void FUN_0041F960();
};
struct FeslFields
{
    int a0, a1, a2, a3, a4, a5, a6, a7;
    int error;
    int b0, b1, b2, b3, b4, b5, b6;
    void *FUN_00424460(unsigned char *, int);
};

struct Logger;
struct LoggerVtable
{
    void *slots[5];
    void(__cdecl *log)(Logger *, int, const char *, ...);
};
struct Logger
{
    LoggerVtable *vtable;
};
extern Logger *DAT_00c1d9e8;
struct Result
{
    char pad[0x20];
    int error;
};
struct Param
{
    int id, state;
    char pad8[0x18];
    int callback;
    int pad24;
    int fallback;
    char pad2c[0xc];
    Result *result;
    char pad3c[0x1c];
    int error;
    void FUN_00422640(FeslFields *);
};
struct Handler
{
    virtual void f0();
    virtual void f1(FeslFields *, int);
};
struct Owner
{
    char pad[0x20];
    unsigned count;
    int pad24;
    Handler *handler;
    Param *begin;
    Param *end;
    void FUN_00425060(Param *);
    void FUN_004250D0();
};
// Processes debug error overrides for pending records.

struct Unknown25450
{
    int pad0[7];
    unsigned flags;
};

extern int *DAT_00BF148C;
struct FeslContext
{
    int FUN_0041FC40(int value);
};
namespace DirtySDK
{
int TagFieldGetNumber(int value, int zero);
}

struct WrapperTarget
{
    void FUN_00424580(int, int);
};
extern int DAT_00BF1490;

extern int DAT_00BF1494;
struct FeslForwardTarget
{
    void FUN_00424580(int context, int value);
};

// Forwards two arguments and a global context pointer to FUN_00424580.

extern int PTR_FUN_00AE36D4;
extern int DAT_00C1DA0C;

class FeslState
{
  public:
    FeslState();
};

// Initializes Fesl state and assigns a monotonically increasing ID.

struct Unknown
{
    int pad[0x22];
    unsigned long long FUN_00425560();
};

struct Args
{
    int a, b;
    volatile int c;
    int d, e, f;
};
// The object's class name is unknown; its vtable is present in the
// instructions.
struct
{
    virtual void slot0();
    virtual void slot4();
    virtual void slot8();
    virtual void slotC();
    virtual void slot10();
    virtual void slot14();
    virtual void slot18(int, Args *, int);

    // From src/ThirdParty_Fesl/0x00424F80_FUN_00424F80.cpp
    // Initializes a six-word argument block and forwards it through virtual slot
    // 0x18.
    // FUNCTION: 0x00424F80
    __declspec(noinline) void FUN_00424F80(int a, int b, int c)
    {
        Args args;
        args.c = 0;
        args.a = 0;
        args.b = 0;
        args.d = 0;
        args.e = 0;
        args.f = 0;
        args.c = b;
        slot18(a, &args, c);
    }
} *object;
void emit(int a, int b, int c)
{
    object->FUN_00424F80(a, b, c);
}

// From src/ThirdParty_Fesl/0x004250D0_FUN_004250D0.cpp
// FUNCTION: 0x004250D0
void Owner::FUN_004250D0()
{
    unsigned n = end - begin;
    for (unsigned i = 0; i < n; ++i)
    {
        if (count <= 0)
            break;
        Param *p = &begin[i];
        if (p->state && p->error && p->error != -102)
        {
            --count;
            if (p->result)
            {
                DAT_00c1d9e8->vtable->log(DAT_00c1d9e8, 0, "TID %i --- returning debug error override, err=%i\n", p->id,
                                          p->error);
                p->result->error = p->error;
                p->state = 2;
                return;
            }
            if (p->callback ? 1 : p->fallback)
            {
                struct Buffer
                {
                    int a0;
                    int a1;
                    int a2;
                    int a3;
                    int a4;
                    int a5;
                    int a6;
                    int a7;
                    int a8;
                    int a9;
                    int a10;
                    int a11;
                    int a12;
                    int a13;
                    int a14;
                    int a15;
                    int a16;
                    int a17;
                    int a18;
                    int a19;
                    int a20;
                    int a21;
                    int a22;
                    int a23;
                    int a24;
                    int a25;
                    int a26;
                    int a27;
                    int a28;
                    int a29;
                    int a30;
                    int a31;
                    int a32;
                    int a33;
                    int a34;
                    int a35;
                    int a36;
                    int a37;
                    int a38;
                    int a39;
                    int a40;
                    int a41;
                    int a42;
                    int a43;
                    int a44;
                    int a45;
                    int a46;
                    int a47;
                    int a48;
                    int a49;
                    int a50;
                    int a51;
                    int a52;
                    int a53;
                    int a54;
                    int a55;
                    int a56;
                    int a57;
                    int a58;
                    int a59;
                    int a60;
                    int a61;
                    int a62;
                    int a63;
                } buffer;
                FeslFields fields;
                fields.FUN_00424460((unsigned char *)&buffer, 256);
                DAT_00c1d9e8->vtable->log(DAT_00c1d9e8, 0, "TID %i --- returning debug error override, err=%i\n", p->id,
                                          p->error);
                handler->f1(&fields, p->id);
                fields.error = p->error;
                p->FUN_00422640(&fields);
                ((FeslData *)&fields)->FUN_0041F960();
            }
            else
            {
                DAT_00c1d9e8->vtable->log(DAT_00c1d9e8, 0, "TID %i --- ignoring debug error override, err=%i\n", p->id,
                                          p->error);
            }
            FUN_00425060(p);
        }
    }
}

// From src/ThirdParty_Fesl/0x00425450_FUN_00425450.cpp
// FUNCTION: 0x00425450
unsigned __stdcall FUN_00425450(Unknown25450 *value)
{
    return value->flags >> 29 & 1;
}

// From src/ThirdParty_Fesl/0x00425460_FUN_00425460.cpp
// FUNCTION: 0x00425460
int __stdcall FUN_00425460(int param_1)
{
    FeslContext *context = (FeslContext *)param_1;
    int value = context->FUN_0041FC40((int)DAT_00BF148C);
    if (value != 0)
        return DirtySDK::TagFieldGetNumber(value, 0);
    return 0;
}

// From src/ThirdParty_Fesl/0x004254C0_FUN_004254C0.cpp
// FUNCTION: 0x004254C0
void __stdcall FUN_004254C0(WrapperTarget *object, int value)
{
    object->FUN_00424580(DAT_00BF1490, value);
}

// From src/ThirdParty_Fesl/0x004254E0_FUN_004254E0.cpp
// FUNCTION: 0x004254E0
void __stdcall FUN_004254E0(FeslForwardTarget *self, int value)
{
    self->FUN_00424580(DAT_00BF1494, value);
}
