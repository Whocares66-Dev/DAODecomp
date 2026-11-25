#include "Math/Vector4f.h"
#include "CCCreatureStats.h"
#include "CClientExoApp.h"
#include "CCArea.h"
#include "CCCreature.h"
#include "SmartData/Attribute.h"
// Candidate for 0x006A8D60 CCCreature::IsStillPerceived.

// CRoom.h cannot be included next to <vector>: IAreaLayout.h declares its own std::vector.
class CRoom {
public:
    bool SeesRoom(CRoom* otherRoom);  // 0x00A285D0
};

// FUNCTION: 0x006A8D60
int CCCreature::IsStillPerceived(unsigned int id, int flag, int, CCArea* area, CRoom* room, const Math::Vector4f*, unsigned char* stealthed)
{
    *stealthed = 0;
    if (area == 0 || room == 0)
        goto failed;
    CCCreature* other = g_clientExoApp->GetCreatureById(id);
    if (other == 0)
        goto failed;
    if (other->areaId != areaId)
        goto failed;
    CRoom* otherRoom = other->room;
    if (!room->SeesRoom(otherRoom))
        goto failed;
    if (IsDead())
        goto failed;
    if ((unsigned char)other->IsActive() != 1)
        goto failed;
    if (other->IsDead())
        goto failed;

    __declspec(align(16)) Math::Vector4f mine;
    __declspec(align(16)) Math::Vector4f theirs;
    mine.v = position.v;
    theirs.v = other->position.v;
    float dist = Math::Vector4f::Distance2D(&theirs, &mine);
    float range = stats.Get()->perceptionRange;
    if (flag != 0)
        range = 60.0f;
    if (!(dist < range))
        goto failed;
    if ((unsigned char)other->IsStealthedHostileTo(CGameObject_data.Get()))
    {
        *stealthed = 1;
        goto failed;
    }
    if (flag) return 1;
    mine.z += 1.7999999523162842;
    theirs.z += 1.7999999523162842;
    if (area->LineOfSight(&mine, &theirs, 0, -1, 0x24)) return 1;
    goto failed;
failed: return 0;
}