// Candidate for 0x006A73E0 CCCreature::HandleMessage_DisplayFloatyMessage.
#include "CCCreature.h"
#include "DisplayFloatyMessage.h"  // verified class header (tools/adopt.py)
#include "FloatyLayer.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"

extern CClientExoApp* g_clientExoApp;
extern CClientOptions* g_ClientOptions;

// FUNCTION: 0x006A73E0
bool CCCreature::HandleMessage_DisplayFloatyMessage(DisplayFloatyMessage* msg)
{
    CCParty* party = g_clientExoApp->GetParty();
    if (party == 0)
    {
        return false;
    }
    bool inParty = party->IsInParty(CGameObject_data.Get()) == 1;
    int style = msg->unk24;
    if (style != 1 && style != 2)
    {
        FloatyLayer::Get()->AddMessageFloaty(this, &msg->text, style, msg->colour, msg->duration);
        return true;
    }
    CClientOptions* opts = g_ClientOptions;
    if (!inParty || !opts->attrD8.Get())
    {
        if (!isHostile.Get())
        {
            return true;
        }
        if (!opts->attrE8.Get())
        {
            return true;
        }
    }
    FloatyLayer::Get()->AddMessageFloaty(this, &msg->text, style, msg->colour, msg->duration);
    return true;
}