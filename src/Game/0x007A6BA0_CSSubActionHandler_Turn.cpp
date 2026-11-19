struct Vector3 {
    float x;
    float y;
    float z;
};

class CDataArrays {
public:
    Vector3* GetVector(unsigned int index);
};

class CCObject {
public:
    int ForScript_IsDead();
};

struct SubAction {
    int pad0[7];
    CDataArrays *arrays;
};

class CSSubActionHandler {
public:
    int pad0[0x13];
    int TurnToward(void *owner, CDataArrays *arrays, Vector3 *v, int a, int b);
    int Turn(void *subAction, void *owner);
};

// FUNCTION: 0x007A6BA0
int CSSubActionHandler::Turn(void *subAction, void *owner)
{
    if (owner != 0) {
        CCObject *obj = (CCObject *)owner;
        if (obj->ForScript_IsDead() == 0) {
            SubAction *sa = (SubAction *)subAction;
            CDataArrays *arr = sa->arrays;
            if (arr != 0) {
                Vector3 *src = arr->GetVector(0);
                __declspec(align(16)) Vector3 local;
                local.x = src->x;
                local.y = src->y;
                local.z = src->z;
                return TurnToward(owner, arr, &local, -1, 1);
            }
        }
    }
    return -1;
}
