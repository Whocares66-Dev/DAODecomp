// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_00426DE0.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/LegacyCommand.h"
#include "DirtySDK/TagField.h"
#include <string.h>

extern const char *DAT_00BF111C;
extern const char *DAT_00BF175C;
extern const char *DAT_00BF1760;
extern unsigned DAT_00BF1764;
extern const char *DAT_00BF1768;
extern const char *DAT_00BF176C;
extern unsigned DAT_00BF1770;
extern unsigned char DAT_00C1D9F0;
extern Fesl::LegacyCommand *PTR_DAT_00bf1120[];

namespace Fesl
{

// FUNCTION: 0x00421660 Fesl::FeslUnknown_00421660::`scalar deleting destructor'

// FUNCTION: 0x00426DE0
FeslUnknown_00426DE0::FeslUnknown_00426DE0(ServiceHubImpl *hub) throw() : FeslUnknown_00421660(hub)
{
    if (!DAT_00C1D9F0)
    {
        DAT_00BF175C = DAT_00BF111C;
        DAT_00BF1760 = "GetNextChunk";
        DAT_00BF1764 = 0;
        DAT_00BF1768 = DAT_00BF111C;
        DAT_00BF176C = "ExpireAllChunks";
        DAT_00BF1770 = 0;
        DAT_00C1D9F0 = 1;
    }
}

static __forceinline bool ReadTxn(FeslUnknown_0041F960 *fields, int *buffer)
{
    unsigned char *field = fields->FUN_0041FC40("TXN");
    if (field)
    {
        DirtySDK::TagFieldGetString(field, reinterpret_cast<unsigned char *>(buffer), 32, (unsigned char *)"");
        return true;
    }
    return false;
}

// FUNCTION: 0x00426E50
LegacyCommand *FeslUnknown_00426DE0::vf04(FeslUnknown_0041F960 *fields)
{
    int buffer[8];
    if (!ReadTxn(fields, buffer))
        return 0;
    LegacyCommand **entry = PTR_DAT_00bf1120;
    while (*entry)
    {
        if (strcmp((*entry)->name, reinterpret_cast<char *>(buffer)) == 0)
            return *entry;
        ++entry;
    }
    return 0;
}

// FUNCTION: 0x00426F00
void FeslUnknown_00426DE0::FUN_00426F00(FeslUnknown_0041F960 *fields)
{
    const char *txn = DAT_00BF1760;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x63686e6b);
    fields->FUN_00424690("TXN", txn);
}

// FUNCTION: 0x00426F30
void FeslUnknown_00426DE0::FUN_00426F30(FeslUnknown_0041F960 *fields)
{
    const char *txn = DAT_00BF176C;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x63686e6b);
    fields->FUN_00424690("TXN", txn);
}

} // namespace Fesl

const char *DAT_00BF111C = "chunk";
const char *DAT_00BF1760 = "GetNextChunk";
unsigned DAT_00BF1764;
const char *DAT_00BF1768;
const char *DAT_00BF176C = "ExpireAllChunks";
unsigned DAT_00BF1770;
unsigned char DAT_00C1D9F0;
