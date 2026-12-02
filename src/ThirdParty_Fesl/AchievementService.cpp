// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/AchievementService.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/LegacyCommand.h"
#include "DirtySDK/TagField.h"
#include <stdio.h>
#include <string.h>

extern Fesl::LegacyCommand *PTR_PTR_00bf1094[];
extern const char DAT_00AE31D8[];
extern const char DAT_00AE3810[];
extern const char DAT_00AE3600[];

extern char DAT_00C1D9ED;
extern void *DAT_00BF1080;
extern void *DAT_00BF1600;
extern const char *DAT_00BF1604;
extern int DAT_00BF1608;
extern void *DAT_00BF160C;
extern const char *DAT_00BF1610;
extern int DAT_00BF1614;
extern void *DAT_00BF1618;
extern const char *DAT_00BF161C;
extern int DAT_00BF1620;
extern void *DAT_00BF1624;
extern const char *DAT_00BF1628;
extern int DAT_00BF162C;
extern void *DAT_00BF1630;
extern const char *DAT_00BF1634;
extern int DAT_00BF1638;
extern void *DAT_00BF163C;
extern const char *DAT_00BF1640;
extern int DAT_00BF1644;
extern void *DAT_00BF1648;
extern const char *DAT_00BF164C;
extern int DAT_00BF1650;
extern void *DAT_00BF1654;
extern const char *DAT_00BF1658;
extern int DAT_00BF165C;
extern void *DAT_00BF1660;
extern const char *DAT_00BF1664;
extern int DAT_00BF1668;
extern void *DAT_00BF166C;
extern const char *DAT_00BF1670;
extern int DAT_00BF1674;
extern void *DAT_00BF1678;
extern const char *DAT_00BF167C;
extern int DAT_00BF1680;
extern void *DAT_00BF1684;
extern const char *DAT_00BF1688;
extern int DAT_00BF168C;
extern void *DAT_00BF1690;
extern const char *DAT_00BF1694;
extern int DAT_00BF1698;

// FUNCTION: 0x00421E40
void Fesl::AchievementService::FUN_00421E40()
{
    if (!DAT_00C1D9ED)
    {
        DAT_00BF1600 = DAT_00BF1080;
        DAT_00BF1604 = "GetOwnerAchievements";
        DAT_00BF1608 = 0;
        DAT_00BF160C = DAT_00BF1080;
        DAT_00BF1610 = "GetOwnerAchievementsByGroup";
        DAT_00BF1614 = 0;
        DAT_00BF1618 = DAT_00BF1080;
        DAT_00BF161C = "GetAchievementDefinitions";
        DAT_00BF1620 = 0;
        DAT_00BF1624 = DAT_00BF1080;
        DAT_00BF1628 = "GetAchievementDefinitionsByGroup";
        DAT_00BF162C = 0;
        DAT_00BF1630 = DAT_00BF1080;
        DAT_00BF1634 = "GetAchievementGroupDefinitions";
        DAT_00BF1638 = 0;
        DAT_00BF163C = DAT_00BF1080;
        DAT_00BF1640 = "GetAchievementHistories";
        DAT_00BF1644 = 0;
        DAT_00BF1648 = DAT_00BF1080;
        DAT_00BF164C = "GetAchievementHistoriesByGroup";
        DAT_00BF1650 = 0;
        DAT_00BF1654 = DAT_00BF1080;
        DAT_00BF1658 = "SetAchievements";
        DAT_00BF165C = 0;
        DAT_00BF1660 = DAT_00BF1080;
        DAT_00BF1664 = "UnsetAchievements";
        DAT_00BF1668 = 0;
        DAT_00BF166C = DAT_00BF1080;
        DAT_00BF1670 = "SynchAchievements";
        DAT_00BF1674 = 0;
        DAT_00BF1678 = DAT_00BF1080;
        DAT_00BF167C = "EvalAchievements";
        DAT_00BF1680 = 0;
        DAT_00BF1684 = DAT_00BF1080;
        DAT_00BF1688 = "EvalAchievementsByGroup";
        DAT_00BF168C = 0;
        DAT_00BF1690 = DAT_00BF1080;
        DAT_00BF1694 = "AchievementStatusChange";
        DAT_00BF1698 = 0;
        DAT_00C1D9ED = 1;
    }
}

namespace Fesl
{

static __forceinline bool ReadTxn(FeslUnknown_0041F960 *fields, int *buffer)
{
    unsigned char *txn = fields->FUN_0041FC40("TXN");
    if (txn)
    {
        DirtySDK::TagFieldGetString(txn, reinterpret_cast<unsigned char *>(buffer), 32, (unsigned char *)"");
        return true;
    }
    return false;
}

// FUNCTION: 0x00425EE0
LegacyCommand *AchievementService::vf04(FeslUnknown_0041F960 *fields)
{
    int buffer[8];
    if (!ReadTxn(fields, buffer))
        return 0;
    LegacyCommand **entry = PTR_PTR_00bf1094;
    while (*entry)
    {
        if (strcmp((*entry)->name, reinterpret_cast<char *>(buffer)) == 0)
            return *entry;
        ++entry;
    }
    return 0;
}

// FUNCTION: 0x00425F90
void AchievementService::FUN_00425F90(FeslUnknown_0041F960 *fields, const char **values, unsigned count,
                                      const char *name)
{
    int key[16];
    int item[16];
    sprintf(reinterpret_cast<char *>(key), "%s.[]", name);
    fields->FUN_00424580(reinterpret_cast<char *>(key), count);
    for (unsigned i = 0; i < count; ++i)
    {
        sprintf(reinterpret_cast<char *>(item), "%s.%d", name, i);
        fields->FUN_00424690(reinterpret_cast<char *>(item), values[i]);
    }
}

// FUNCTION: 0x00426020
void AchievementService::FUN_00426020(FeslUnknown_0041F960 *fields, const char **names, unsigned count, int chunkSize)
{
    const char *txn = DAT_00BF161C;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636869);
    fields->FUN_00424690(DAT_00AE31D8, txn);
    FUN_00425F90(fields, names, count, DAT_00AE3810);
    fields->FUN_00424580(DAT_00AE3600, chunkSize);
}

// FUNCTION: 0x00426080
void AchievementService::FUN_00426080(FeslUnknown_0041F960 *fields, const char **names, unsigned count, int chunkSize)
{
    const char *txn = DAT_00BF1628;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636869);
    fields->FUN_00424690(DAT_00AE31D8, txn);
    FUN_00425F90(fields, names, count, DAT_00AE3810);
    fields->FUN_00424580(DAT_00AE3600, chunkSize);
}

// FUNCTION: 0x004260E0
void AchievementService::FUN_004260E0(FeslUnknown_0041F960 *fields, const char **names, unsigned count, int chunkSize)
{
    const char *txn = DAT_00BF1634;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636869);
    fields->FUN_00424690(DAT_00AE31D8, txn);
    FUN_00425F90(fields, names, count, DAT_00AE3810);
    fields->FUN_00424580(DAT_00AE3600, chunkSize);
}

// FUNCTION: 0x0042B980
void AchievementService::FUN_0042B980(FeslUnknown_0041F960 *fields, const AchievementService::Owner *owners,
                                      unsigned count, const char *name, const char *metadata)
{
    int value[8];
    int countName[16];
    int itemName[16];
    sprintf(reinterpret_cast<char *>(countName), "%s.[]", name);
    fields->FUN_00424580(reinterpret_cast<char *>(countName), count);
    for (unsigned i = 0; i < count; ++i)
    {
        sprintf(reinterpret_cast<char *>(itemName), "%s.%d", name, i);
        sprintf(reinterpret_cast<char *>(value), "%I64d", owners[i].id);
        fields->FUN_00424690(reinterpret_cast<char *>(itemName), reinterpret_cast<char *>(value));
    }
    if (count > 0)
        fields->FUN_00424580(metadata, owners->type);
}

// FUNCTION: 0x0042BAC0
void AchievementService::FUN_0042BAC0(FeslUnknown_0041F960 *fields, const AchievementService::Owner *owner,
                                      const char **names, unsigned count, const AchievementService::Source *source)
{
    int buffer[8];
    if (owner)
    {
        fields->FUN_00424580("ownerType", owner->type);
        sprintf(reinterpret_cast<char *>(buffer), "%I64d", owner->id);
        fields->FUN_00424690("ownerId", reinterpret_cast<char *>(buffer));
    }
    FUN_00425F90(fields, names, count, "names");
    if (source)
    {
        fields->FUN_00424690("sourceType", source->type);
        sprintf(reinterpret_cast<char *>(buffer), "%I64d", source->id);
        fields->FUN_00424690("sourceId", reinterpret_cast<char *>(buffer));
    }
}

// FUNCTION: 0x0042BB70
void AchievementService::FUN_0042BB70(FeslUnknown_0041F960 *fields, const Owner *owners, unsigned ownerCount,
                                      const char **names, unsigned nameCount, unsigned chunkSize)
{
    const char *txn = DAT_00BF1604;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636869);
    fields->FUN_00424690("TXN", txn);
    FUN_0042B980(fields, owners, ownerCount, "ownerIds", "ownerType");
    FUN_00425F90(fields, names, nameCount, "names");
    fields->FUN_00424580("chunkSize", chunkSize);
}

// FUNCTION: 0x0042BBF0
void AchievementService::FUN_0042BBF0(FeslUnknown_0041F960 *fields, const Owner *owners, unsigned ownerCount,
                                      const char **names, unsigned nameCount, unsigned chunkSize)
{
    const char *txn = DAT_00BF1610;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636869);
    fields->FUN_00424690("TXN", txn);
    FUN_0042B980(fields, owners, ownerCount, "ownerIds", "ownerType");
    FUN_00425F90(fields, names, nameCount, "names");
    fields->FUN_00424580("chunkSize", chunkSize);
}

// FUNCTION: 0x0042BC70
void AchievementService::FUN_0042BC70(FeslUnknown_0041F960 *fields, const Owner *owner, const char **names,
                                      unsigned count, DateRange *range, unsigned chunkSize)
{
    int buffer[8];
    const char *txn = DAT_00BF1640;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636869);
    fields->FUN_00424690("TXN", txn);
    if (owner)
    {
        fields->FUN_00424580("ownerType", owner->type);
        sprintf(reinterpret_cast<char *>(buffer), "%I64d", owner->id);
        fields->FUN_00424690("ownerId", reinterpret_cast<char *>(buffer));
    }
    FUN_00425F90(fields, names, count, "names");
    if (range)
        FUN_0042BA50(fields, range, "startdate", "enddate");
    fields->FUN_00424580("chunkSize", chunkSize);
}

// FUNCTION: 0x0042BD30
void AchievementService::FUN_0042BD30(FeslUnknown_0041F960 *fields, const Owner *owner, const char **names,
                                      unsigned count, DateRange *range, unsigned chunkSize)
{
    int buffer[8];
    const char *txn = DAT_00BF164C;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636869);
    fields->FUN_00424690("TXN", txn);
    if (owner)
    {
        fields->FUN_00424580("ownerType", owner->type);
        sprintf(reinterpret_cast<char *>(buffer), "%I64d", owner->id);
        fields->FUN_00424690("ownerId", reinterpret_cast<char *>(buffer));
    }
    FUN_00425F90(fields, names, count, "names");
    if (range)
        FUN_0042BA50(fields, range, "startdate", "enddate");
    fields->FUN_00424580("chunkSize", chunkSize);
}

// FUNCTION: 0x0042BDF0
void AchievementService::FUN_0042BDF0(FeslUnknown_0041F960 *fields, const Owner *owner, const char **names,
                                      unsigned count, const Source *source)
{
    const char *txn = DAT_00BF1658;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636869);
    fields->FUN_00424690("TXN", txn);
    FUN_0042BAC0(fields, owner, names, count, source);
}

// FUNCTION: 0x0042BE40
void AchievementService::FUN_0042BE40(FeslUnknown_0041F960 *fields, const Owner *owner, const char **names,
                                      unsigned count, const Source *source)
{
    const char *txn = DAT_00BF1664;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636869);
    fields->FUN_00424690("TXN", txn);
    FUN_0042BAC0(fields, owner, names, count, source);
}

// FUNCTION: 0x0042BE90
void AchievementService::FUN_0042BE90(FeslUnknown_0041F960 *fields, const Owner *owner, const char **names,
                                      unsigned count)
{
    int buffer[8];
    const char *txn = DAT_00BF1670;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636869);
    fields->FUN_00424690("TXN", txn);
    if (owner)
    {
        fields->FUN_00424580("ownerType", owner->type);
        sprintf(reinterpret_cast<char *>(buffer), "%I64d", owner->id);
        fields->FUN_00424690("ownerId", reinterpret_cast<char *>(buffer));
    }
    FUN_00425F90(fields, names, count, "names");
}

// FUNCTION: 0x0042BF20
void AchievementService::FUN_0042BF20(FeslUnknown_0041F960 *fields, const Owner *owner, const char **names,
                                      unsigned count)
{
    int buffer[8];
    const char *txn = DAT_00BF167C;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636869);
    fields->FUN_00424690("TXN", txn);
    if (owner)
    {
        fields->FUN_00424580("ownerType", owner->type);
        sprintf(reinterpret_cast<char *>(buffer), "%I64d", owner->id);
        fields->FUN_00424690("ownerId", reinterpret_cast<char *>(buffer));
    }
    FUN_00425F90(fields, names, count, "names");
}

// FUNCTION: 0x0042BFB0
void AchievementService::FUN_0042BFB0(FeslUnknown_0041F960 *fields, const Owner *owner, const char **names,
                                      unsigned count)
{
    int buffer[8];
    const char *txn = DAT_00BF1688;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636869);
    fields->FUN_00424690("TXN", txn);
    if (owner)
    {
        fields->FUN_00424580("ownerType", owner->type);
        sprintf(reinterpret_cast<char *>(buffer), "%I64d", owner->id);
        fields->FUN_00424690("ownerId", reinterpret_cast<char *>(buffer));
    }
    FUN_00425F90(fields, names, count, "names");
}

} // namespace Fesl

const char DAT_00AE31D8[] = "TXN";
const char DAT_00AE3810[] = "names";
const char DAT_00AE3600[] = "chunkSize";
char DAT_00C1D9ED;
void *DAT_00BF1080 = (void *)"achi";
void *DAT_00BF1600 = (void *)"";
const char *DAT_00BF1604;
int DAT_00BF1608;
void *DAT_00BF160C = (void *)"";
const char *DAT_00BF1610;
int DAT_00BF1614;
void *DAT_00BF1618 = (void *)"";
const char *DAT_00BF161C;
int DAT_00BF1620;
void *DAT_00BF1624 = (void *)"";
const char *DAT_00BF1628;
int DAT_00BF162C;
void *DAT_00BF1630 = (void *)"";
const char *DAT_00BF1634;
int DAT_00BF1638;
void *DAT_00BF163C = (void *)"";
const char *DAT_00BF1640;
int DAT_00BF1644;
void *DAT_00BF1648 = (void *)"";
const char *DAT_00BF164C;
int DAT_00BF1650;
void *DAT_00BF1654 = (void *)"";
const char *DAT_00BF1658;
int DAT_00BF165C;
void *DAT_00BF1660 = (void *)"";
const char *DAT_00BF1664;
int DAT_00BF1668;
void *DAT_00BF166C = (void *)"";
const char *DAT_00BF1670;
int DAT_00BF1674;
void *DAT_00BF1678 = (void *)"";
const char *DAT_00BF167C;
int DAT_00BF1680;
void *DAT_00BF1684 = (void *)"";
const char *DAT_00BF1688;
int DAT_00BF168C;
const char *DAT_00BF1694;
int DAT_00BF1698;
