#include "CCCreature.h"
#include "CClientExoApp.h"
#include "GroupHostility.h"

// FUNCTION: 0x006A2B80
int CCCreature::IsHostileTo(int otherId)
{
    GroupHostility* hostility = g_clientExoApp->groupHostility;
    int result = 0;
    if (hostility != 0)
    {
        unsigned int id = CGameObject_data.Get();
        result = hostility->ForScript_IsObjectHostile(id, (unsigned int)otherId);
    }
    return result;
}