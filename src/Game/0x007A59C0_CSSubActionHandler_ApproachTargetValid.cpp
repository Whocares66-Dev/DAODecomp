#include "CCObject.h"
namespace SmartData {
}


class CSSubActionHandler {
public:
    static bool __stdcall ApproachTargetValid(void *target, void *creature, float distance, int allowDead);
};

// FUNCTION: 0x007A59C0
bool __stdcall CSSubActionHandler::ApproachTargetValid(void *target, void *creature, float distance, int allowDead)
{
    CCObject *t = (CCObject *)target;
    CCObject *c = (CCObject *)creature;
    if (t == 0) {
        return false;
    }
    if (t->ForScript_IsDead() != 0) {
        if (allowDead == 0) {
            return false;
        }
    }
    if (c->areaId != t->areaId) {
        return false;
    }
    int a = t->CGameObject_data.Get();
    int b = c->CGameObject_data.Get();
    if (b == a && distance == 0.0f) {
        return false;
    }
    return true;
}
