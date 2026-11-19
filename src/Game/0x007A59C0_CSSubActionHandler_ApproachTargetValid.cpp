namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class CCObject {
public:
    int ForScript_IsDead();
    int pad0;
    SmartData::Attribute attr;
    int pad1[0x93];
    int field254;
};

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
    if (c->field254 != t->field254) {
        return false;
    }
    int a = t->attr.Get();
    int b = c->attr.Get();
    if (b == a && distance == 0.0f) {
        return false;
    }
    return true;
}
