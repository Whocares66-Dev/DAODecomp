namespace SmartData {
class Attribute {
public:
    int Get();
};
}

namespace world {
class Hit {
public:
    int pad0[4];
    int kind;
    int value;
};
}

#define DAOH_HAS_world_Hit
#define DAOH_STATIC_s_guiTargetedPlayer SmartData::Attribute
#include <GameModeExplore.h>

// FUNCTION: 0x0070F270
void GameModeExplore::UpdateCursor()
{
    CastCursorRay();
    world::Hit* hit = PickUnderCursor();
    cursorObject = -1;
    cursorHit = 0;
    groundWalkable = false;
    int id = s_guiTargetedPlayer.Get();
    if (id != 0 && id != -1) {
        cursorObject = id;
        return;
    }
    if (hit != 0) {
        if (hit->kind == 2) {
            cursorObject = hit->value;
            return;
        }
        if (hit->kind == 1) {
            cursorHit = hit;
            groundWalkable = CanMoveTo(hit);
        }
    }
}
