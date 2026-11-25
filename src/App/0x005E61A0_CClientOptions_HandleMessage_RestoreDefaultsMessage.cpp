// Candidate for 0x005E61A0 CClientOptions::HandleMessage_RestoreDefaultsMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "RestoreDefaultsMessage.h"  // verified class header (tools/adopt.py)

#include "CClientOptions.h"


// FUNCTION: 0x005E61A0
bool CClientOptions::HandleMessage_RestoreDefaultsMessage(const RestoreDefaultsMessage& msg)
{
    RestoreTabDefaults(msg.unk4);
    return true;
}
