// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <string.h>
#include "DirtySDK/TagField.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_00428480.h"
#include "Fesl/LegacyCommand.h"
#include "ServiceHubImpl.h"

extern Fesl::LegacyCommand *DAT_00BF1358[];
extern const char *DAT_00BF1AE4;
extern const char *DAT_00BF1B08;
int FUN_0041E160(unsigned value);

static __forceinline bool ReadTxn(Fesl::FeslUnknown_0041F960 *fields, int *buffer)
{
    unsigned char *txn = fields->FUN_0041FC40("TXN");
    if (txn)
    {
        DirtySDK::TagFieldGetString(txn, reinterpret_cast<unsigned char *>(buffer), 32, (unsigned char *)"");
        return true;
    }
    return false;
}

// Finds the stats command whose name matches the TXN tag.
// FUNCTION: 0x00428480
Fesl::LegacyCommand *Fesl::FeslUnknown_00428480::vf04(FeslUnknown_0041F960 *fields)
{
    int buffer[8];
    if (!ReadTxn(fields, buffer))
        return 0;

    LegacyCommand **entry = DAT_00BF1358;
    while (*entry)
    {
        if (strcmp((*entry)->name, reinterpret_cast<char *>(buffer)) == 0)
            return *entry;
        ++entry;
    }
    return 0;
}

// FUNCTION: 0x004286D0
void Fesl::FeslUnknown_00428480::FUN_004286D0(FeslUnknown_0041F960 *request, const char *key, int ownerType,
                                              int minRank, int maxRank, unsigned periodId, int periodPast,
                                              int rankOrder)
{
    const char *txn = DAT_00BF1AE4;
    request->FUN_0041FE20();
    request->SetMessageType(0x72616e6b);
    request->FUN_00424690("TXN", txn);
    FUN_00428640(request, key, ownerType, minRank, maxRank, periodId, periodPast, rankOrder);
}

// FUNCTION: 0x00428810
void Fesl::FeslUnknown_00428480::FUN_00428810(FeslUnknown_0041F960 *request, const char *key, unsigned periodId)
{
    const char *txn = DAT_00BF1B08;
    request->FUN_0041FE20();
    request->SetMessageType(0x72616e6b);
    request->FUN_00424690("TXN", txn);
    request->FUN_00424690("key", key);
    request->FUN_00424580("periodId", FUN_0041E160(periodId));
}

const char *DAT_00BF1AE4;
const char *DAT_00BF1B08;
