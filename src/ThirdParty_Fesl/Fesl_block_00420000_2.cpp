// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include <string.h>
#include "TransactorImpl.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/NextChunkReader.h"
#include "Fesl/MemCheckRequest.h"
#include "Fesl/GameRecord.h"
#include "Fesl/FeslUnknown_004235B0.h"
#include "Fesl/FeslUnknown_00426370.h"
#include "DirtySDK/TagField.h"

extern Fesl::Debug *DAT_00C1D9E8;

static __forceinline int FieldNumber(unsigned char *field, int fallback)
{
    return DirtySDK::TagFieldGetNumber(reinterpret_cast<const char *>(field), fallback);
}

static __forceinline void FieldString(unsigned char *field, char *out, int size)
{
    DirtySDK::TagFieldGetString(field, reinterpret_cast<unsigned char *>(out), size, (unsigned char *)"");
}

// From src/ThirdParty_Fesl/0x00420850_FUN_00420850.cpp
// FUNCTION: 0x00420850
void TransactorImpl::OnClosed()
{
    Fesl::Debug *logger = DAT_00C1D9E8;
    logger->Write("conn broken\n");
    unk33C0->FUN_00423500(0, 0);
}

// From src/ThirdParty_Fesl/0x00420880_FUN_00420880.cpp
// Logs a connection error and forwards it to the connection state listeners.
// FUNCTION: 0x00420880
void TransactorImpl::OnError(int error)
{
    Fesl::Debug *logger = DAT_00C1D9E8;
    int local = error;
    logger->Printf(0, "conn err %d\n", error);
    unk33C0->FUN_00423500(0, reinterpret_cast<int>(&local));
}

static __forceinline bool ReadDefinitionString(Fesl::TxnPacket *owner, const char *key, char *out)
{
    unsigned char *field = owner->Find(key);
    if (field)
    {
        FieldString(field, out, 32);
        return true;
    }
    out[0] = 0;
    return false;
}

struct MemcheckText32
{
    int v[8];
};
__forceinline bool ReadMemcheckString(unsigned char *p, MemcheckText32 &value)
{
    if (p)
    {
        FieldString(p, (char *)&value, 32);
        return true;
    }
    ((char *)&value)[0] = 0;
    return false;
}

