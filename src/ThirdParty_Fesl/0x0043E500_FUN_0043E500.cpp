#include "Stub.h"

struct FeslInput
{
    Stub *input;
    int pos;
    bool FUN_004223B0(void *buffer, int size, unsigned *status);
};

namespace Fesl
{
struct FeslDate
{
    void FeslDate_Constructor_or_Destructor();
};
struct FeslDateTime : FeslDate
{
    int pad0[25];
    int unk64;
    int pad68[4];
    FeslDateTime *FUN_0043C3A0(const FeslDateTime &);
};
} // namespace Fesl

struct Container
{
    Fesl::FeslDateTime *FUN_00437BF0(int key);
};
struct Context;
struct FeslLookup
{
    virtual void vfunction0();
    virtual void vfunction4(Context *, int);
    Container *FUN_00439C00(const char *key);
};
struct Context
{
    int unk0;
    char key[0x74];
    int unk78;
    void FUN_0043E500(Stub *input, int);
};
struct __single_inheritance FeslObject;
typedef void (FeslObject::*Callback)(Context *, int);
struct FeslContainer
{
    void FUN_00437E20(Callback, Context *, int);
};
struct FeslObject : FeslLookup
{
    int pad4[39];
    FeslContainer callbacks;
    void FUN_0043D000(Fesl::FeslDateTime *);
    int FUN_00437650(unsigned code);
};
struct Service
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
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual FeslObject *get();
};
extern Service *DAT_00C1D9E4;
bool __fastcall FUN_004371B0(Context *);
int FUN_0041E7B0(int, int, int);

__forceinline void Notify(Context *context, int result)
{
    FeslObject *service = DAT_00C1D9E4->get();
    service->callbacks.FUN_00437E20(&FeslObject::vfunction4, context, result);
}

// Reads the response, updates the achievement record on success, and notifies
// listeners.
// FUNCTION: 0x0043E500
void Context::FUN_0043E500(Stub *input, int)
{
    unsigned status = input->GetDword_0x20();
    FeslInput stream;
    stream.pos = 0;
    stream.input = input;
    Fesl::FeslDateTime date;
    int buffer[8];
    while (!status && stream.FUN_004223B0(buffer, sizeof(buffer), &status))
    {
    }

    if (!status)
    {
        ++unk78;
        if (FUN_004371B0(this))
        {
            FeslLookup *lookup = DAT_00C1D9E4->get();
            Container *container = lookup->FUN_00439C00(key);
            if (container)
            {
                Fesl::FeslDateTime *entry = container->FUN_00437BF0(unk78);
                if (entry)
                {
                    date.FUN_0043C3A0(*entry);
                    date.unk64 = 1;
                    DAT_00C1D9E4->get()->FUN_0043D000(&date);
                    date.FeslDate_Constructor_or_Destructor();
                }
            }
        }
        FUN_0041E7B0('ACHI', 'EVNP', 0);
        FeslObject *service = DAT_00C1D9E4->get();
        int result = service->FUN_00437650(0);
        Notify(this, result);
    }
    else
    {
        unsigned code = input->GetDword_0x20();
        FeslObject *service = DAT_00C1D9E4->get();
        int result = service->FUN_00437650(code);
        Notify(this, result);
    }
}
