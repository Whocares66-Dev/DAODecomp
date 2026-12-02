#pragma once

#include "Fesl/FeslUnknown_00421660.h"
#include "Fesl/FeslUnknown_00431180.h"

class ServiceHubImpl;

namespace Fesl
{

class FeslUnknown_0041F960;
struct LegacyCommand;
struct StatUpdate;

// The FESL stats ("rank") service: UpdateStats, GetStats, GetStatsForOwners, GetRankedStats and the leaderboard
// requests (command table 0x004231C0, 0x00BF1358). The factory 0x00428870 allocates 0xC bytes: primary vftable
// 0x00AE3D44 (14 slots) and the FeslUnknown_00421660 base at +4 (vftable 0x00AE3D34, hub at +8).
class FeslUnknown_00428480 : public FeslUnknown_00431180, public FeslUnknown_00421660
{
  public:
    // A leaderboard key and its sort order (0x44 bytes), written by 0x004285A0.
    struct RankedKey
    {
        char key[64];
        unsigned rankOrder;
    };

    explicit FeslUnknown_00428480(::ServiceHubImpl *hub);
    void FUN_004231C0(); // 0x004231C0, fills the stats command table

    virtual int vf00();                                        // slot 0, 0x00428460 (folded)
    virtual LegacyCommand *vf04(FeslUnknown_0041F960 *fields); // slot 1, 0x00428480
    virtual __forceinline ~FeslUnknown_00428480()
    {
    } // slot 2, 0x0042B840 (folded scalar deleting)
    virtual void FUN_0042CD40(FeslUnknown_0041F960 *fields, StatUpdate *updates, unsigned count); // slot 3, 0x0042CD40
    virtual void FUN_0042CFC0(FeslUnknown_0041F960 *fields, void *owner, int a, unsigned b, int c,
                              int d); // slot 4, 0x0042CFC0
    virtual void FUN_0042D020(FeslUnknown_0041F960 *fields, const void *owners, unsigned count, const char **keys,
                              unsigned keyCount, unsigned periodId); // slot 5, 0x0042D020
    virtual void FUN_0042D110(FeslUnknown_0041F960 *fields, void *owner, void *entries, unsigned count,
                              unsigned periodId, unsigned periodPast); // slot 6, 0x0042D110
    virtual void FUN_0042D1D0(FeslUnknown_0041F960 *fields, void *owner, int a, unsigned b, int c,
                              int d); // slot 7, 0x0042D1D0
    virtual void FUN_0042D230(FeslUnknown_0041F960 *fields, void *owners, unsigned count, void *entries,
                              unsigned entryCount, unsigned periodId); // slot 8, 0x0042D230
    virtual void FUN_0042D2A0(FeslUnknown_0041F960 *fields, void *owners, unsigned count, const char **keys,
                              unsigned keyCount, unsigned periodId); // slot 9, 0x0042D2A0
    virtual void FUN_004286D0(FeslUnknown_0041F960 *request, const char *key, int ownerType, int minRank, int maxRank,
                              unsigned periodId, int periodPast, int rankOrder); // slot 10, 0x004286D0
    virtual void FUN_004287A0(FeslUnknown_0041F960 *request, const char *key, int ownerType, int minRank, int maxRank,
                              unsigned periodId, int periodPast, const char **values, unsigned count,
                              int rankOrder); // slot 11, 0x004287A0
    virtual void FUN_00428730(FeslUnknown_0041F960 *request, const char *key, int minRank, int maxRank,
                              unsigned periodId, int periodPast, int rankOrder); // slot 12, 0x00428730
    virtual void FUN_00428810(FeslUnknown_0041F960 *request, const char *key,
                              unsigned periodId); // slot 13, 0x00428810

    void FUN_00428530(FeslUnknown_0041F960 *request, const char **values, unsigned count);   // 0x00428530
    void FUN_004285A0(FeslUnknown_0041F960 *request, const RankedKey *keys, unsigned count); // 0x004285A0
    void FUN_00428640(FeslUnknown_0041F960 *request, const char *key, int ownerType, int minRank, int maxRank,
                      unsigned periodId, int periodPast, int rankOrder); // 0x00428640
};

typedef char FeslUnknown_00428480_RankedKey_size[sizeof(FeslUnknown_00428480::RankedKey) == 0x44 ? 1 : -1];
typedef char FeslUnknown_00428480_size[sizeof(FeslUnknown_00428480) == 0xC ? 1 : -1];

} // namespace Fesl
