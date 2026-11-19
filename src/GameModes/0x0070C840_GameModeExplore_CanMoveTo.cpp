struct Vec4f { float x, y, z, w; };

class MovementParameters {
public:
    int moverId;
};

class MovementPath {
public:
    char pad0[0x10];
    MovementParameters* parameters;
};

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class CCCreature {
public:
    MovementPath* Movement();
    char pad0[4];
    SmartData::Attribute attr4;
};

class CCParty;

class CCArea {
public:
    int IsLocationSafe(Vec4f* p, MovementPath* path, bool flag);
};

class CClientExoApp {
public:
    CCParty* GetParty();
    int GetControlledCreatureId();
    CCCreature* GetCreatureById(unsigned int id);
    CCArea* GetControlledCreatureArea();
};

extern CClientExoApp* g_clientExoApp;

struct CanMoveRequest {
    int pad0[4];
    int type;
    int pad14;
    char flag;
};

class GameModeExplore {
public:
    bool CanMoveTo(void* param);
};

// FUNCTION: 0x0070C840
bool GameModeExplore::CanMoveTo(void* param)
{
    CanMoveRequest* req = (CanMoveRequest*)param;
    CCArea* area;
    if (req != 0 && req->type == 1 && req->flag != 0) {
        if (g_clientExoApp->GetParty() != 0) {
            unsigned int id;
            if (g_clientExoApp == 0)
                id = 0xffffffff;
            else
                id = g_clientExoApp->GetControlledCreatureId();
            CCCreature* creature = g_clientExoApp->GetCreatureById(id);
            area = g_clientExoApp->GetControlledCreatureArea();
            if (creature != 0 && area != 0) {
                MovementPath* path = creature->Movement();
                if (path != 0) {
                    MovementParameters* p = path->parameters;
                    int saved = p->moverId;
                    p->moverId = creature->attr4.Get();
                    int safe = area->IsLocationSafe((Vec4f*)param, path, false);
                    path->parameters->moverId = saved;
                    if (safe)
                        return true;
                }
            }
        }
    }
    return false;
}
