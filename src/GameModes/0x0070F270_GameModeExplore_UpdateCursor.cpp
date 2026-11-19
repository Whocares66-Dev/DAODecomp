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

class GameModeExplore {
public:
    static SmartData::Attribute s_guiTargetedPlayer;
    void CastCursorRay();
    world::Hit* PickUnderCursor();
    bool CanMoveTo(world::Hit* hit);
    char pad0[0xcc];
    int cursorObject;
    world::Hit* cursorHit;
    bool groundWalkable;
    void UpdateCursor();
};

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
