#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "CClientExoApp.h"
#include "CCParty.h"
#include "PlotManager.h"
#include "LocString.h"

extern CClientExoApp* g_clientExoApp;

static __forceinline int StackPushString(const ECBase::ECString& s)
{
    return g_pVirtualMachine->StackPushString(const_cast<ECBase::ECString*>(&s));
}

// FUNCTION: 0x006640B0
int ScriptCommand::GETPLOTSUMMARY(int commandId, int argumentCount)
{
    ECBase::ECString plotGuid;
    int flagId;
    if (!g_pVirtualMachine->StackPopString(&plotGuid))
        return -639;
    if (!g_pVirtualMachine->StackPopInteger(&flagId))
        return -639;

    ECBase::ECString result;
    CCParty* party = g_clientExoApp->GetParty();
    if (party && party->plotManager) {
        result = *party->plotManager->GetFlagJournalText(&plotGuid, flagId).GetText();
    }

    static ECBase::ECString g_plotSummaryOpenTag(L"<summary>");
    static ECBase::ECString g_plotSummaryCloseTag(L"</summary>");

    unsigned int open = result.find(g_plotSummaryOpenTag, 0);
    unsigned int close = result.find(g_plotSummaryCloseTag, 0);
    if (open == (unsigned int)-1 || close == (unsigned int)-1) {
        if (!StackPushString(L""))
            return -638;
        return 0;
    } else {
        open += g_plotSummaryOpenTag.size();
        result = result.CheckedSubstring(open, close - open);
        if (!StackPushString(result))
            return -638;
        return 0;
    }
}
