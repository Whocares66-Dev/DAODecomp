// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "ServiceHubImpl.h"
#include "Fesl/DefaultConnectionManager.h"
#include "Fesl/LoginCredentials.h"
#include "Fesl/TxnPacket.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct FeslObject
{
    int unk00, unk04, unk08, unk0C;
    FeslObject *FUN_00431D70(const FeslObject &other);
    void FUN_00435560(const char *data);
    void FUN_00435FE0(const FeslObject *param);
};

// From src/ThirdParty_Fesl/0x00435FE0_FUN_00435FE0.cpp
// Filters an optional object pointer, copies it into the embedded FeslObject,
// then updates the trailing data.
// FUNCTION: 0x00435FE0
void FeslObject::FUN_00435FE0(const FeslObject *param)
{
    FeslObject *value;
    if (param != 0)
    {
        unsigned p = (unsigned)param;
        value = (FeslObject *)(p & ((*(const int *)param != 4) - 1));
    }
    else
    {
        value = (FeslObject *)0;
    }
    ((FeslObject *)((char *)this + 0x10))->FUN_00431D70(*value);
    FUN_00435560((const char *)this + 0x4c0);
}
