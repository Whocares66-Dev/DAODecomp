#pragma once
#include "NoWinClassMacros.h"
// Drafted by tools/gen_headers.py for GuiFSCommand: verify and fix; every line
// is from what matched files prove. sizeof 0x1 (structs.csv / matched files), 0
// virtual slots own, 0 overrides.
#include <string>
#include <stddef.h>
class GuiCursorHost;
class GuiMovie;
namespace ECBase
{
class ECString;
}

class GuiFSCommand
{
  public:
    static void ActivateContext(int unused, const char *text);       // 0x0051C000
    static void AddTokenObserver(GuiMovie *movie, const char *name); // 0x0051B3E0
    static void AdvanceFrame(GuiMovie *movie);                       // 0x0051CCC0
    static void BlockGameMessage(int unused, const char *text);      // 0x0051C2A0
    static void BlockGameMessagesByDefault(int unused,
                                           const char *text); // 0x0051C390
    static void BlockGameState(int unused, const char *text); // 0x00521940
    static void BlockGameStatesByDefault(int unused,
                                         const char *text);  // 0x0051C120
    static void CreateContext(int unused, const char *text); // 0x0051BF70
    static void CreatureCanUseItem(GuiMovie *movie,
                                   const char *name);             // 0x00715180
    static void DeactivateContext(int unused, const char *name);  // 0x0051C090
    static void EnableGameMessage(int unused, const char *text);  // 0x0051C1B0
    static void EnableGameState(int unused, const char *text);    // 0x00521840
    static void FirstPrereqOf(GuiMovie *movie, const char *name); // 0x00715F70
    static void FormatFloat(GuiMovie *movie, const char *text);   // 0x0051D4B0
    static void Get2DAHash(GuiMovie *movie, const char *name);    // 0x0051EA00
    static void Get2DAValue(GuiMovie *movie, const char *text);   // 0x00520D30
    static void Get2DAValueByColumnName(GuiMovie *movie,
                                        const char *text); // 0x00521320
    static void Get2DAValueByIndex(GuiMovie *movie,
                                   const char *name); // 0x005215D0
    static void Get2DAValueByRowIndexColumnHash(GuiMovie *movie,
                                                const char *name); // 0x00520F80
    static void Get2DAValueByRowIndexColumnName(GuiMovie *movie,
                                                const char *name); // 0x00521120
    static void GetGameStateValue_Float(GuiMovie *movie,
                                        const char *name); // 0x00521A40
    static void GetItemRequirements(GuiMovie *movie,
                                    const char *name);           // 0x00715440
    static void GetItemStat(GuiMovie *movie, const char *name);  // 0x007152F0
    static void GetM2DAValue(GuiMovie *movie, const char *text); // 0x00520AD0
    static void GetM2DAValueByIndex(GuiMovie *movie,
                                    const char *text);            // 0x00520870
    static void GetNum2DARows(GuiMovie *movie, const char *name); // 0x0051C4B0
    static void GetNumMembers(GuiMovie *movie, const char *name); // 0x0051BE40
    static void GetObjectNameByID(GuiMovie *movie,
                                  const char *name);             // 0x007160B0
    static void GetTlkString(GuiMovie *movie, const char *text); // 0x0051EAE0
    static void GetValue(GuiMovie *movie, const char *name);     // 0x0051D3B0
    static void HasAbility(GuiMovie *movie, const char *name);   // 0x00715CA0
    static void HasAbilityPreRequisites(GuiMovie *movie,
                                        const char *name);         // 0x00715E10
    static void HasAchievement(GuiMovie *movie, const char *name); // 0x007163D0
    static void HideGuiScene(int unused, const char *name);        // 0x0051B840
    static void IsModalAbilityActive(GuiMovie *movie,
                                     const char *name);             // 0x00716250
    static void ListMemberNames(GuiMovie *movie, const char *name); // 0x00520340
    static void ListTacticAbilities(GuiMovie *movie,
                                    const char *text); // 0x00714FD0
    static void ListTacticActions(GuiMovie *movie,
                                  const char *text); // 0x00714E20
    static void ListTacticBaseConditions(GuiMovie *param_1,
                                         char *param_2); // 0x00714A00
    static void ListTacticConditions(GuiMovie *movie,
                                     const char *text);            // 0x00714AF0
    static void ListTacticItems(GuiMovie *param_1, char *param_2); // 0x00714770
    static void ListTacticModalAbilities(GuiMovie *param_1,
                                         char *param_2);             // 0x00714D30
    static void ListTacticTargets(GuiMovie *param_1, char *param_2); // 0x00714860
    static void LoadModule(GuiMovie *movie, const char *text);       // 0x0051B8D0
    static void LoadMovie(int unused, const char *name);             // 0x0051B720
    static void PlayGUISound(int unused, const char *text);          // 0x0051BB60
    static void PlayMovie(int unused, const char *name);             // 0x0051B790
    static void PlaySound(int unused, const char *name);             // 0x0051D300
    static void PopContext(int unused, const char *text);            // 0x0051FA40
    static void PostMessage(int unused, const char *text);           // 0x0051B680
    static void PushContext(int unused, const char *text);           // 0x005205A0
    static void QuitGame();                                          // 0x0051BB50
    static void RemoveTokenObserver(GuiMovie *movie,
                                    const char *name); // 0x0051B570
    static void RemoveTokenObserverByID(GuiMovie *movie,
                                        const char *name); // 0x005207A0
    static void ReplaceDesignerTags(GuiMovie *movie,
                                    const char *text);            // 0x0051F410
    static void SendMessage(int unused, const char *text);        // 0x0051B5E0
    static void SetCursor(GuiCursorHost *host, const char *text); // 0x0051C420
    static void SetTimeScale(GuiMovie *movie, const char *text);  // 0x0051BEE0
    static void SetValue(int unused, const char *text);           // 0x0051BD40
    static void SetValueUnicode(int unused, const char *text);    // 0x0051F6E0
    static void StopGUISound(int unused, const char *text);       // 0x0051BC50
    static void StopMovie(const ECBase::ECString &fallback,
                          const char *name);           // 0x0051CBF0
    static void Warning(int unused, const char *text); // 0x0051B3A0

    char pad_0000[0x1]; // +0x0 to the end, nothing proves a field
};
typedef char GuiFSCommand_size[sizeof(GuiFSCommand) == 0x1 ? 1 : -1];
