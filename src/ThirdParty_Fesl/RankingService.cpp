// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <string.h>
#include "DirtySDK/TagField.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/RankingService.h"
#include "Fesl/LegacyCommand.h"
#include "Fesl/FeslStatService.h"
#include "ServiceHubImpl.h"
#include <stdio.h>

namespace Fesl
{
extern LegacyCommand *g_rankCommandTable[];
extern LegacyCommand g_rankCmdUpdateStats;
extern LegacyCommand g_rankCmdGetStats;
extern LegacyCommand g_rankCmdGetRankedStats;
extern LegacyCommand g_rankCmdGetStatsForOwners;
extern LegacyCommand g_rankCmdGetRankedStatsForOwners;
extern LegacyCommand g_rankCmdGetTopN;
extern LegacyCommand g_rankCmdGetTopNAndMe;
extern LegacyCommand g_rankCmdGetTopNAndStats;
extern LegacyCommand g_rankCmdGetDateRange;
} // namespace Fesl
int FUN_0041E160(unsigned value);
void FUN_004277E0(Fesl::TxnPacket *object, const char *name, unsigned mask);

static __forceinline bool ReadTxn(Fesl::TxnPacket *fields, int *buffer)
{
    unsigned char *txn = fields->Find("TXN");
    if (txn)
    {
        DirtySDK::TagFieldGetString(txn, reinterpret_cast<unsigned char *>(buffer), 32, (unsigned char *)"");
        return true;
    }
    return false;
}

// Finds the stats command whose name matches the TXN tag.
// FUNCTION: 0x00428480
Fesl::LegacyCommand *Fesl::RankingService::vf04(TxnPacket *fields)
{
    int buffer[8];
    if (!ReadTxn(fields, buffer))
        return 0;

    LegacyCommand **entry = g_rankCommandTable;
    while (*entry)
    {
        if (strcmp((*entry)->name, reinterpret_cast<char *>(buffer)) == 0)
            return *entry;
        ++entry;
    }
    return 0;
}

// FUNCTION: 0x00428530
void Fesl::RankingService::WriteKeys(TxnPacket *fields, const char **keys, unsigned count)
{
    int keyStorage[8];
    char *key = (char *)keyStorage;
    unsigned i = 0;
    if (count > 0)
    {
        do
        {
            sprintf(key, "keys.%d", i);
            fields->SetString(key, keys[i]);
            ++i;
        } while (i < count);
    }
    fields->SetNumber("keys.[]", count);
}

// FUNCTION: 0x004285A0
void Fesl::RankingService::WriteRankedKeys(TxnPacket *fields, const RankedKey *keys, unsigned count)
{
    int storage[8];
    char *buffer = (char *)storage;
    for (unsigned i = 0; i < count; ++i, ++keys)
    {
        sprintf(buffer, "keys.%d", i);
        fields->SetString(buffer, keys->key);
        sprintf(buffer, "rankOrders.%d", i);
        fields->SetNumber(buffer, keys->rankOrder);
    }
    fields->SetNumber("keys.[]", count);
    fields->SetNumber("rankOrders.[]", count);
}

// FUNCTION: 0x00428640
void Fesl::RankingService::WriteLeaderboard(TxnPacket *fields, const char *key, int ownerType, int minRank, int maxRank,
                                            unsigned periodId, int periodPast, int rankOrder)
{
    fields->SetString("key", key);
    fields->SetNumber("ownerType", ownerType);
    fields->SetNumber("minRank", minRank);
    fields->SetNumber("maxRank", maxRank);
    fields->SetNumber("periodId", FUN_0041E160(periodId));
    fields->SetNumber("periodPast", periodPast);
    fields->SetNumber("rankOrder", rankOrder);
}

// FUNCTION: 0x004286D0
void Fesl::RankingService::GetTopN(TxnPacket *fields, const char *key, int ownerType, int minRank, int maxRank,
                                   unsigned periodId, int periodPast, int rankOrder)
{
    const char *txn = g_rankCmdGetTopN.name;
    fields->Clear();
    fields->SetMessageType(0x72616e6b);
    fields->SetString("TXN", txn);
    WriteLeaderboard(fields, key, ownerType, minRank, maxRank, periodId, periodPast, rankOrder);
}

// FUNCTION: 0x00428730
void Fesl::RankingService::GetTopNAndMe(TxnPacket *fields, const char *key, int minRank, int maxRank, unsigned periodId,
                                        int periodPast, int rankOrder)
{
    const char *txn = g_rankCmdGetTopNAndMe.name;
    fields->Clear();
    fields->SetMessageType(0x72616e6b);
    fields->SetString("TXN", txn);
    WriteLeaderboard(fields, key, 1, minRank, maxRank, periodId, periodPast, rankOrder);
    fields->SetNumber("includeUser", 1);
}

// FUNCTION: 0x004287A0
void Fesl::RankingService::GetTopNAndStats(TxnPacket *fields, const char *key, int ownerType, int minRank, int maxRank,
                                           unsigned periodId, int periodPast, const char **keys, unsigned keyCount,
                                           int rankOrder)
{
    const char *txn = g_rankCmdGetTopNAndStats.name;
    fields->Clear();
    fields->SetMessageType(0x72616e6b);
    fields->SetString("TXN", txn);
    WriteLeaderboard(fields, key, ownerType, minRank, maxRank, periodId, periodPast, rankOrder);
    WriteKeys(fields, keys, keyCount);
}

// FUNCTION: 0x00428810
void Fesl::RankingService::GetDateRange(TxnPacket *fields, const char *key, unsigned periodId)
{
    const char *txn = g_rankCmdGetDateRange.name;
    fields->Clear();
    fields->SetMessageType(0x72616e6b);
    fields->SetString("TXN", txn);
    fields->SetString("key", key);
    fields->SetNumber("periodId", FUN_0041E160(periodId));
}

// Creates the stats service for the shared hub.
// FUNCTION: 0x00428870
Fesl::RankingService *FUN_00428870(ServiceHubImpl *hub)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory = DAT_00C1D9E0 ? DAT_00C1D9E0->vf07_Allocate(sizeof(Fesl::RankingService), 0)
                                : malloc(sizeof(Fesl::RankingService));
    return memory ? new (memory) Fesl::RankingService(hub) : 0;
}

// The service interface's first slot is shared with the account service's (0x00428460).
int Fesl::RankingService::vf00()
{
    return reinterpret_cast<int>(GetHub()->feslTransactor);
}

// FUNCTION: 0x0042C2E0
void FUN_0042C2E0(Fesl::TxnPacket *request, const char *prefix, Fesl::StatValue *stats, unsigned count)
{
    int keyStorage[16];
    int valueStorage[16];
    char *key = (char *)keyStorage;
    char *value = (char *)valueStorage;
    sprintf(key, "%ss.[]", prefix);
    request->SetNumber(key, count);
    for (unsigned i = 0; i < count; ++i)
    {
        sprintf(key, "%ss.%d.ut", prefix, i);
        request->SetNumber(key, stats[i].type);
        sprintf(key, "%ss.%d.k", prefix, i);
        request->SetString(key, stats[i].name);
        sprintf(key, "%ss.%d.v", prefix, i);
        sprintf(value, "%.4f", (double)stats[i].value);
        request->SetString(key, value);
        sprintf(key, "%ss.%d.t", prefix, i);
        request->SetString(key, stats[i].text);
        sprintf(key, "%ss.%d.pt", prefix, i);
        FUN_004277E0(request, key, stats[i].flags);
    }
}

// FUNCTION: 0x0042CD40
void Fesl::RankingService::UpdateStats(TxnPacket *fields, StatUpdate *updates, unsigned count)
{
    int id[8], key[16], prefix[16];
    const char *value = g_rankCmdUpdateStats.name;
    fields->Clear();
    fields->SetMessageType(0x72616e6b);
    fields->SetString("TXN", value);
    unsigned i = 0;
    if (count > 0)
    {
        StatUpdate *update = updates;
        do
        {
            StatOwner owner = update->owner;
            if (owner.persona)
            {
                sprintf((char *)key, "u.%d.o", i);
                sprintf((char *)id, "%I64d", owner.persona);
                fields->SetString((char *)key, (char *)id);
                sprintf((char *)key, "u.%d.ot", i);
                fields->SetNumber((char *)key, owner.type);
            }
            sprintf((char *)prefix, "u.%d.", i);
            FUN_0042C2E0(fields, (char *)prefix, update->stats, update->count);
            ++i;
            ++update;
        } while (i < count);
    }
    fields->SetNumber("u.[]", count);
}

// FUNCTION: 0x0042CE70
void Fesl::RankingService::WriteOwners(TxnPacket *fields, const StatOwner *owners, unsigned count)
{
    int keyStorage[8];
    int valueStorage[8];
    char *key = (char *)keyStorage;
    char *value = (char *)valueStorage;
    fields->SetNumber("owners.[]", count);
    if (owners)
    {
        for (unsigned i = 0; i < count; ++i, ++owners)
        {
            sprintf(key, "owners.%d.ownerId", i);
            sprintf(value, "%I64d", owners->persona);
            fields->SetString(key, value);
            sprintf(key, "owners.%d.ownerType", i);
            fields->SetNumber(key, owners->type);
        }
    }
}

// FUNCTION: 0x0042CF20
void Fesl::RankingService::WriteOwnerQuery(TxnPacket *fields, const StatOwner *owner, const char **keys,
                                           unsigned keyCount, unsigned periodId, int periodPast)
{
    int storage[8];
    char *buffer = (char *)storage;
    if (owner)
    {
        sprintf(buffer, "%I64d", owner->persona);
        fields->SetString("owner", buffer);
        fields->SetNumber("ownerType", owner->type);
    }
    fields->SetNumber("periodId", FUN_0041E160(periodId));
    fields->SetNumber("periodPast", periodPast);
    WriteKeys(fields, keys, keyCount);
}

// FUNCTION: 0x0042CFC0
void Fesl::RankingService::GetStats(TxnPacket *fields, const StatOwner *owner, const char **keys, unsigned keyCount,
                                    unsigned periodId, int periodPast)
{
    const char *txn = g_rankCmdGetStats.name;
    fields->Clear();
    fields->SetMessageType(0x72616e6b);
    fields->SetString("TXN", txn);
    WriteOwnerQuery(fields, owner, keys, keyCount, periodId, periodPast);
}

// FUNCTION: 0x0042D020
void Fesl::RankingService::GetStatsForOwners(TxnPacket *fields, const StatOwner *owners, unsigned ownerCount,
                                             const char **keys, unsigned keyCount, unsigned periodId)
{
    const char *txn = g_rankCmdGetStatsForOwners.name;
    fields->Clear();
    fields->SetMessageType(0x72616e6b);
    fields->SetString("TXN", txn);
    fields->SetNumber("owners.[]", ownerCount);
    if (owners)
    {
        for (unsigned i = 0; i < ownerCount; ++i)
        {
            int keyStorage[8];
            int valueStorage[8];
            char *key = (char *)keyStorage;
            char *value = (char *)valueStorage;
            sprintf(key, "owners.%d.ownerId", i);
            sprintf(value, "%I64d", owners[i].persona);
            fields->SetString(key, value);
            sprintf(key, "owners.%d.ownerType", i);
            fields->SetNumber(key, owners[i].type);
        }
    }
    fields->SetNumber("periodId", FUN_0041E160(periodId));
    WriteKeys(fields, keys, keyCount);
}

// FUNCTION: 0x0042D110
void Fesl::RankingService::GetRankedStats(TxnPacket *fields, const StatOwner *owner, const RankedKey *keys,
                                          unsigned keyCount, unsigned periodId, int periodPast)
{
    int storage[8];
    const char *txn = g_rankCmdGetRankedStats.name;
    fields->Clear();
    fields->SetMessageType(0x72616e6b);
    fields->SetString("TXN", txn);
    if (owner)
    {
        sprintf((char *)storage, "%I64d", owner->persona);
        fields->SetString("owner", (char *)storage);
        fields->SetNumber("ownerType", owner->type);
    }
    fields->SetNumber("periodId", FUN_0041E160(periodId));
    fields->SetNumber("periodPast", periodPast);
    WriteRankedKeys(fields, keys, keyCount);
}

// FUNCTION: 0x0042D1D0
void Fesl::RankingService::GetRankedStats(TxnPacket *fields, const StatOwner *owner, const char **keys,
                                          unsigned keyCount, unsigned periodId, int periodPast)
{
    const char *txn = g_rankCmdGetRankedStats.name;
    fields->Clear();
    fields->SetMessageType(0x72616e6b);
    fields->SetString("TXN", txn);
    WriteOwnerQuery(fields, owner, keys, keyCount, periodId, periodPast);
}

// FUNCTION: 0x0042D230
void Fesl::RankingService::GetRankedStatsForOwners(TxnPacket *fields, const StatOwner *owners, unsigned ownerCount,
                                                   const RankedKey *keys, unsigned keyCount, unsigned periodId)
{
    const char *txn = g_rankCmdGetRankedStatsForOwners.name;
    fields->Clear();
    fields->SetMessageType(0x72616e6b);
    fields->SetString("TXN", txn);
    WriteOwners(fields, owners, ownerCount);
    fields->SetNumber("periodId", FUN_0041E160(periodId));
    WriteRankedKeys(fields, keys, keyCount);
}

// FUNCTION: 0x0042D2A0
void Fesl::RankingService::GetRankedStatsForOwners(TxnPacket *fields, const StatOwner *owners, unsigned ownerCount,
                                                   const char **keys, unsigned keyCount, unsigned periodId)
{
    const char *txn = g_rankCmdGetRankedStatsForOwners.name;
    fields->Clear();
    fields->SetMessageType(0x72616e6b);
    fields->SetString("TXN", txn);
    WriteOwners(fields, owners, ownerCount);
    fields->SetNumber("periodId", FUN_0041E160(periodId));
    WriteKeys(fields, keys, keyCount);
}
