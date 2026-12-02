#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "TakeScreenshotMessage.h"
#include "LocString.h"
#include "GameModeController.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"

extern ECBase::ECString g_emptyString;
extern CClientOptions *g_ClientOptions;

// FUNCTION: 0x00653700
int ScriptCommand::TAKESCREENSHOT(int, int argc)
{
    int mode = 0;
    int id1 = 0;
    int id2 = 0;
    int id3 = 0;
    ECBase::ECString name;
    ECBase::ECString text;
    if (argc > 0)
    {
        if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
            return -639;
        if (!(g_pVirtualMachine->StackPopInteger(&id1) && g_pVirtualMachine->StackPopInteger(&id2) &&
              g_pVirtualMachine->StackPopInteger(&id3) && g_pVirtualMachine->StackPopString(&name)))
            return -639;
    }
    if (g_ClientOptions->autoScreenshots.Get() == 0)
        return 0;
    switch (id3)
    {
    case 0:
        text = *LocString(0x615f3).GetText();
        break;
    case 1:
        text = *LocString(0x615f2).GetText();
        break;
    case 2:
        text = *LocString(0x61bbc).GetText();
        if (text.size() == 0)
            text = *LocString(0x615f3).GetText();
        break;
    case 3:
        text = *LocString(0x61bbb).GetText();
        if (text.size() == 0)
            text = *LocString(0x615f2).GetText();
        break;
    }
    bool bad = !LocString(id1).EnsureResolved() || !LocString(id2).EnsureResolved();
    if (!bad)
    {
        TakeScreenshotMessage msg;
        msg.hideInterface = mode != 0;
        msg.title = *LocString(id1).GetText();
        msg.description = *LocString(id2).GetText();
        msg.screenshotType = text;
        msg.storyEventIdText = name;
        GameModeController *gm = g_clientExoApp->gameModeController;
        gm->HandleMessage_TakeScreenshotMessage(msg);
        if (g_ClientOptions->autoScreenshotsNotification.Get() && g_clientExoApp->GetParty() != 0)
        {
            LocString *alert;
            CCParty *party;
            (alert = &LocString(0x60afc), party = g_clientExoApp->GetParty(),
             party->notifications.AddScreenshotAlert(reinterpret_cast<unsigned int>(alert->GetText()),
                                                     reinterpret_cast<unsigned int>(&g_emptyString), 0));
        }
    }
    return 0;
}
