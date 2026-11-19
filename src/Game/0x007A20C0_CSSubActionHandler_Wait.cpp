class CDataArrays {
public:
    int GetInteger(unsigned int index);
};

class CCObject {
public:
    int ForScript_IsDead();
};

struct SubAction {
    int pad0[5];
    int field14;
    int pad1;
    CDataArrays *arrays;
    int RemainingMs(SubAction *self);
};

class CSSubActionHandler {
public:
    int Wait(void *subAction, void *owner);
};

// FUNCTION: 0x007A20C0
int CSSubActionHandler::Wait(void *subAction, void *owner)
{
    SubAction *sa = (SubAction *)subAction;
    int v = sa->arrays->GetInteger(0);
    if (sa->field14 == 0) {
        sa->field14 = v;
    }
    if (owner != 0) {
        CCObject *obj = (CCObject *)owner;
        if (obj->ForScript_IsDead() != 1) {
            int remaining = ((SubAction *)this)->RemainingMs(sa);
            return remaining <= 0;
        }
    }
    return -1;
}
