// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/AchievementService.h"
#include "Fesl/LegacyCommand.h"

namespace Fesl
{
extern char g_achiCommandsInitialized;
extern const char *g_achiDomain;
extern LegacyCommand g_achiCmdGetOwnerAchievements;
extern LegacyCommand g_achiCmdGetOwnerAchievementsByGroup;
extern LegacyCommand g_achiCmdGetAchievementDefinitions;
extern LegacyCommand g_achiCmdGetAchievementDefinitionsByGroup;
extern LegacyCommand g_achiCmdGetAchievementGroupDefinitions;
extern LegacyCommand g_achiCmdGetAchievementHistories;
extern LegacyCommand g_achiCmdGetAchievementHistoriesByGroup;
extern LegacyCommand g_achiCmdSetAchievements;
extern LegacyCommand g_achiCmdUnsetAchievements;
extern LegacyCommand g_achiCmdSynchAchievements;
extern LegacyCommand g_achiCmdEvalAchievements;
extern LegacyCommand g_achiCmdEvalAchievementsByGroup;
extern LegacyCommand g_achiCmdAchievementStatusChange;
} // namespace Fesl

// FUNCTION: 0x00421E40
void Fesl::AchievementService::FUN_00421E40()
{
    if (!g_achiCommandsInitialized)
    {
        g_achiCmdGetOwnerAchievements.context = g_achiDomain;
        g_achiCmdGetOwnerAchievements.name = "GetOwnerAchievements";
        g_achiCmdGetOwnerAchievements.code = 0;
        g_achiCmdGetOwnerAchievementsByGroup.context = g_achiDomain;
        g_achiCmdGetOwnerAchievementsByGroup.name = "GetOwnerAchievementsByGroup";
        g_achiCmdGetOwnerAchievementsByGroup.code = 0;
        g_achiCmdGetAchievementDefinitions.context = g_achiDomain;
        g_achiCmdGetAchievementDefinitions.name = "GetAchievementDefinitions";
        g_achiCmdGetAchievementDefinitions.code = 0;
        g_achiCmdGetAchievementDefinitionsByGroup.context = g_achiDomain;
        g_achiCmdGetAchievementDefinitionsByGroup.name = "GetAchievementDefinitionsByGroup";
        g_achiCmdGetAchievementDefinitionsByGroup.code = 0;
        g_achiCmdGetAchievementGroupDefinitions.context = g_achiDomain;
        g_achiCmdGetAchievementGroupDefinitions.name = "GetAchievementGroupDefinitions";
        g_achiCmdGetAchievementGroupDefinitions.code = 0;
        g_achiCmdGetAchievementHistories.context = g_achiDomain;
        g_achiCmdGetAchievementHistories.name = "GetAchievementHistories";
        g_achiCmdGetAchievementHistories.code = 0;
        g_achiCmdGetAchievementHistoriesByGroup.context = g_achiDomain;
        g_achiCmdGetAchievementHistoriesByGroup.name = "GetAchievementHistoriesByGroup";
        g_achiCmdGetAchievementHistoriesByGroup.code = 0;
        g_achiCmdSetAchievements.context = g_achiDomain;
        g_achiCmdSetAchievements.name = "SetAchievements";
        g_achiCmdSetAchievements.code = 0;
        g_achiCmdUnsetAchievements.context = g_achiDomain;
        g_achiCmdUnsetAchievements.name = "UnsetAchievements";
        g_achiCmdUnsetAchievements.code = 0;
        g_achiCmdSynchAchievements.context = g_achiDomain;
        g_achiCmdSynchAchievements.name = "SynchAchievements";
        g_achiCmdSynchAchievements.code = 0;
        g_achiCmdEvalAchievements.context = g_achiDomain;
        g_achiCmdEvalAchievements.name = "EvalAchievements";
        g_achiCmdEvalAchievements.code = 0;
        g_achiCmdEvalAchievementsByGroup.context = g_achiDomain;
        g_achiCmdEvalAchievementsByGroup.name = "EvalAchievementsByGroup";
        g_achiCmdEvalAchievementsByGroup.code = 0;
        g_achiCmdAchievementStatusChange.context = g_achiDomain;
        g_achiCmdAchievementStatusChange.name = "AchievementStatusChange";
        g_achiCmdAchievementStatusChange.code = 0;
        g_achiCommandsInitialized = 1;
    }
}
