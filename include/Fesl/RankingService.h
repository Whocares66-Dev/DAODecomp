#pragma once

#include "Fesl/FeslUnknown_00421660.h"
#include "Fesl/FeslUnknown_00431180.h"

class ServiceHubImpl;

namespace Fesl
{

class TxnPacket;
struct LegacyCommand;
struct StatUpdate;
struct StatOwner;

// The FESL stats ("rank") service: UpdateStats, GetStats, GetStatsForOwners, GetRankedStats and the leaderboard
// requests (command table 0x004231C0, 0x00BF1358). The factory 0x00428870 allocates 0xC bytes: primary vftable
// 0x00AE3D44 (14 slots) and the FeslUnknown_00421660 base at +4 (vftable 0x00AE3D34, hub at +8).
class RankingService : public FeslUnknown_00431180, public FeslUnknown_00421660
{
  public:
    // A leaderboard key and its sort order (0x44 bytes), written by 0x004285A0.
    struct RankedKey
    {
        char key[64];
        unsigned rankOrder;
    };

    explicit __forceinline RankingService(::ServiceHubImpl *hub) : FeslUnknown_00421660(hub)
    {
        FUN_004231C0();
    }
    void FUN_004231C0(); // 0x004231C0, fills the stats command table

    virtual int vf00();                             // slot 0, 0x00428460 (folded)
    virtual LegacyCommand *vf04(TxnPacket *fields); // slot 1, 0x00428480
    virtual __forceinline ~RankingService()
    {
    } // slot 2, 0x0042B840 (folded scalar deleting)
    // The requests, one slot per command of the table (TXN names). VC8 lays an overload set out in reverse
    // declaration order: each pair below is declared slot 7 before slot 6, slot 9 before slot 8.
    virtual void UpdateStats(TxnPacket *fields, StatUpdate *updates, unsigned count); // slot 3, 0x0042CD40
    virtual void GetStats(TxnPacket *fields, const StatOwner *owner, const char **keys, unsigned keyCount,
                          unsigned periodId, int periodPast); // slot 4, 0x0042CFC0
    virtual void GetStatsForOwners(TxnPacket *fields, const StatOwner *owners, unsigned ownerCount, const char **keys,
                                   unsigned keyCount, unsigned periodId); // slot 5, 0x0042D020
    virtual void GetRankedStats(TxnPacket *fields, const StatOwner *owner, const char **keys, unsigned keyCount,
                                unsigned periodId, int periodPast); // slot 7, 0x0042D1D0
    virtual void GetRankedStats(TxnPacket *fields, const StatOwner *owner, const RankedKey *keys, unsigned keyCount,
                                unsigned periodId, int periodPast); // slot 6, 0x0042D110
    virtual void GetRankedStatsForOwners(TxnPacket *fields, const StatOwner *owners, unsigned ownerCount,
                                         const char **keys, unsigned keyCount,
                                         unsigned periodId); // slot 9, 0x0042D2A0
    virtual void GetRankedStatsForOwners(TxnPacket *fields, const StatOwner *owners, unsigned ownerCount,
                                         const RankedKey *keys, unsigned keyCount,
                                         unsigned periodId); // slot 8, 0x0042D230
    virtual void GetTopN(TxnPacket *fields, const char *key, int ownerType, int minRank, int maxRank, unsigned periodId,
                         int periodPast, int rankOrder); // slot 10, 0x004286D0
    virtual void GetTopNAndStats(TxnPacket *fields, const char *key, int ownerType, int minRank, int maxRank,
                                 unsigned periodId, int periodPast, const char **keys, unsigned keyCount,
                                 int rankOrder); // slot 11, 0x004287A0
    virtual void GetTopNAndMe(TxnPacket *fields, const char *key, int minRank, int maxRank, unsigned periodId,
                              int periodPast, int rankOrder);                         // slot 12, 0x00428730
    virtual void GetDateRange(TxnPacket *fields, const char *key, unsigned periodId); // slot 13, 0x00428810

    void WriteKeys(TxnPacket *fields, const char **keys, unsigned count);           // 0x00428530
    void WriteRankedKeys(TxnPacket *fields, const RankedKey *keys, unsigned count); // 0x004285A0
    void WriteLeaderboard(TxnPacket *fields, const char *key, int ownerType, int minRank, int maxRank,
                          unsigned periodId, int periodPast, int rankOrder);      // 0x00428640
    void WriteOwners(TxnPacket *fields, const StatOwner *owners, unsigned count); // 0x0042CE70
    void WriteOwnerQuery(TxnPacket *fields, const StatOwner *owner, const char **keys, unsigned keyCount,
                         unsigned periodId, int periodPast); // 0x0042CF20
};

typedef char FeslUnknown_00428480_RankedKey_size[sizeof(RankingService::RankedKey) == 0x44 ? 1 : -1];
typedef char FeslUnknown_00428480_size[sizeof(RankingService) == 0xC ? 1 : -1];

} // namespace Fesl
