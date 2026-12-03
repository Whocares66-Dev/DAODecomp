// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/LegacyCommand.h"
#include "Fesl/RankingService.h"

namespace Fesl
{
char g_rankCommandsInitialized;
const char *g_rankDomain = "rank";
LegacyCommand g_rankCmdUpdateStats = {"", 0, 0};
LegacyCommand g_rankCmdGetStats = {"", 0, 0};
LegacyCommand g_rankCmdGetRankedStats = {"", 0, 0};
LegacyCommand g_rankCmdGetStatsForOwners = {"", 0, 0};
LegacyCommand g_rankCmdGetRankedStatsForOwners = {"", 0, 0};
LegacyCommand g_rankCmdGetTopN = {"", 0, 0};
LegacyCommand g_rankCmdGetTopNAndMe = {"", 0, 0};
LegacyCommand g_rankCmdGetTopNAndStats = {"", 0, 0};
LegacyCommand g_rankCmdGetDateRange = {"", 0, 0};
LegacyCommand g_rankCmdTransactionException = {"", 0, 0};
LegacyCommand *g_rankCommandTable[] = {
    &g_rankCmdUpdateStats,
    &g_rankCmdGetStats,
    &g_rankCmdGetStatsForOwners,
    &g_rankCmdGetRankedStats,
    &g_rankCmdGetRankedStatsForOwners,
    &g_rankCmdGetTopN,
    &g_rankCmdGetTopNAndMe,
    &g_rankCmdGetTopNAndStats,
    &g_rankCmdGetDateRange,
    &g_rankCmdTransactionException,
    0,
};
} // namespace Fesl

// FUNCTION: 0x004231C0
void Fesl::RankingService::FUN_004231C0()
{
    if (!g_rankCommandsInitialized)
    {
        g_rankCmdUpdateStats.context = g_rankDomain;
        g_rankCmdUpdateStats.name = "UpdateStats";
        g_rankCmdUpdateStats.code = 0;
        g_rankCmdGetStats.context = g_rankDomain;
        g_rankCmdGetStats.name = "GetStats";
        g_rankCmdGetStats.code = 0;
        g_rankCmdGetStatsForOwners.context = g_rankDomain;
        g_rankCmdGetStatsForOwners.name = "GetStatsForOwners";
        g_rankCmdGetStatsForOwners.code = 0;
        g_rankCmdGetRankedStats.context = g_rankDomain;
        g_rankCmdGetRankedStats.name = "GetRankedStats";
        g_rankCmdGetRankedStats.code = 0;
        g_rankCmdGetRankedStatsForOwners.context = g_rankDomain;
        g_rankCmdGetRankedStatsForOwners.name = "GetRankedStatsForOwners";
        g_rankCmdGetRankedStatsForOwners.code = 0;
        g_rankCmdGetTopN.context = g_rankDomain;
        g_rankCmdGetTopN.name = "GetTopN";
        g_rankCmdGetTopN.code = 0;
        g_rankCmdGetTopNAndMe.context = g_rankDomain;
        g_rankCmdGetTopNAndMe.name = "GetTopNAndMe";
        g_rankCmdGetTopNAndMe.code = 0;
        g_rankCmdGetTopNAndStats.context = g_rankDomain;
        g_rankCmdGetTopNAndStats.name = "GetTopNAndStats";
        g_rankCmdGetTopNAndStats.code = 0;
        g_rankCmdGetDateRange.context = g_rankDomain;
        g_rankCmdGetDateRange.name = "GetDateRange";
        g_rankCmdGetDateRange.code = 0;
        g_rankCmdTransactionException.context = g_rankDomain;
        g_rankCmdTransactionException.name = "TransactionException";
        g_rankCmdTransactionException.code = 0;
        g_rankCommandsInitialized = 1;
    }
}
