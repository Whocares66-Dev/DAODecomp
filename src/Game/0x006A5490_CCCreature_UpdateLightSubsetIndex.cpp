#include "CClientExoApp.h"
#include "CCCreature.h"
#include "CCArea.h"
#include "Location.h"
#include "Pathfinding/World.h"  // verified class header (tools/adopt.py)

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x006A5490
void CCCreature::UpdateLightSubsetIndex()
{
    CCArea* area = GetArea();
    if (area != 0)
    {
        Location loc;
        int subset = -1;
        loc.orientation.x = 0.0f;
        loc.orientation.y = 0.0f;
        loc.orientation.z = 0.0f;
        loc.areaId = area->CGameObject_data.Get();
        loc.position.v = position.v;
        g_clientExoApp->pathfindingWorld->GetCellData((void*)&loc, 0, &subset);
        SetLightSubsetIndex(subset);
    }
}