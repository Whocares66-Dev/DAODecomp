// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/GameSummaryService.h"
#include "Fesl/LegacyCommand.h"

namespace Fesl
{
extern unsigned char g_gsumCommandsInitialized;
extern const char *g_gsumDomain;
extern LegacyCommand g_gsumCmdGetSessionId;
extern LegacyCommand g_gsumCmdStartReport;
extern LegacyCommand g_gsumCmdAddGameSummary;
extern LegacyCommand g_gsumCmdAddTeamInfo;
extern LegacyCommand g_gsumCmdAddPlayerInfo;
extern LegacyCommand g_gsumCmdAddGameEvents;
extern LegacyCommand g_gsumCmdAddGameData;
extern LegacyCommand g_gsumCmdAddStats;
extern LegacyCommand g_gsumCmdAddAchievements;
extern LegacyCommand g_gsumCmdEndReport;
extern LegacyCommand g_gsumCmdGetGameHistory;
extern LegacyCommand g_gsumCmdGetGameSummary;
extern LegacyCommand g_gsumCmdGetPlayerInfo;
extern LegacyCommand g_gsumCmdGetTeamInfo;
extern LegacyCommand g_gsumCmdGetGameData;
extern LegacyCommand g_gsumCmdGetGameEvents;
} // namespace Fesl

extern Fesl::LegacyCommand DAT_00BF19E4;

// FUNCTION: 0x00422F20
void Fesl::GameSummaryService::FUN_00422F20()
{
    if (!Fesl::g_gsumCommandsInitialized)
    {
        Fesl::g_gsumCmdGetSessionId.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdGetSessionId.name = "GetSessionId";
        Fesl::g_gsumCmdGetSessionId.code = 0;
        Fesl::g_gsumCmdStartReport.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdStartReport.name = "StartReport";
        Fesl::g_gsumCmdStartReport.code = 0;
        Fesl::g_gsumCmdAddGameSummary.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdAddGameSummary.name = "AddGameSummary";
        Fesl::g_gsumCmdAddGameSummary.code = 0;
        Fesl::g_gsumCmdAddTeamInfo.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdAddTeamInfo.name = "AddTeamInfo";
        Fesl::g_gsumCmdAddTeamInfo.code = 0;
        Fesl::g_gsumCmdAddPlayerInfo.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdAddPlayerInfo.name = "AddPlayerInfo";
        Fesl::g_gsumCmdAddPlayerInfo.code = 0;
        Fesl::g_gsumCmdAddGameEvents.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdAddGameEvents.name = "AddGameEvents";
        Fesl::g_gsumCmdAddGameEvents.code = 0;
        Fesl::g_gsumCmdAddGameData.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdAddGameData.name = "AddGameData";
        Fesl::g_gsumCmdAddGameData.code = 0;
        Fesl::g_gsumCmdAddStats.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdAddStats.name = "AddStats";
        Fesl::g_gsumCmdAddStats.code = 0;
        Fesl::g_gsumCmdAddAchievements.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdAddAchievements.name = "AddAchievements";
        Fesl::g_gsumCmdAddAchievements.code = 0;
        Fesl::g_gsumCmdEndReport.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdEndReport.name = "EndReport";
        Fesl::g_gsumCmdEndReport.code = 0;
        Fesl::g_gsumCmdGetGameHistory.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdGetGameHistory.name = "GetGameHistory";
        Fesl::g_gsumCmdGetGameHistory.code = 0;
        Fesl::g_gsumCmdGetGameSummary.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdGetGameSummary.name = "GetGameSummary";
        Fesl::g_gsumCmdGetGameSummary.code = 0;
        Fesl::g_gsumCmdGetPlayerInfo.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdGetPlayerInfo.name = "GetPlayerInfo";
        Fesl::g_gsumCmdGetPlayerInfo.code = 0;
        Fesl::g_gsumCmdGetTeamInfo.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdGetTeamInfo.name = "GetTeamInfo";
        Fesl::g_gsumCmdGetTeamInfo.code = 0;
        Fesl::g_gsumCmdGetGameData.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdGetGameData.name = "GetGameData";
        Fesl::g_gsumCmdGetGameData.code = 0;
        Fesl::g_gsumCmdGetGameEvents.context = Fesl::g_gsumDomain;
        Fesl::g_gsumCmdGetGameEvents.name = "GetGameEvents";
        Fesl::g_gsumCmdGetGameEvents.code = 0;
        DAT_00BF19E4.context = Fesl::g_gsumDomain;
        DAT_00BF19E4.name = "GameSummaryUpdateState";
        DAT_00BF19E4.code = 0;
        Fesl::g_gsumCommandsInitialized = 1;
    }
}
