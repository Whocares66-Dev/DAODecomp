class CGameEffect {
public:
    char pad0[0x28];
    int field28;
    int GetAnimationPriority();
};

class Stub {
public:
    int GetDword_0x0();
};

class CCObject {
public:
    char pad0[0xe8];
    Stub* effectList;
    void QueueExecuteEffect(CGameEffect* param_1);
    unsigned char HasCommandOfType(int type);
    void QueueEffectAnimation(CGameEffect* param_2);
};

// FUNCTION: 0x006977C0
void CCObject::QueueEffectAnimation(CGameEffect* param_2)
{
    if (effectList == 0) {
        return;
    }
    CGameEffect* e = (CGameEffect*)effectList->GetDword_0x0();
    bool bl;
    if (e != 0 && (bl = true, param_2->field28 == 1) && param_2->GetAnimationPriority() >= e->GetAnimationPriority()) {
    } else {
        bl = false;
    }
    int p = param_2->GetAnimationPriority();
    if (p > 0) {
        CCObject* self = (CCObject*)((char*)this - 0x70);
        if (self->HasCommandOfType(0x20) == 0 || bl) {
            self->QueueExecuteEffect(param_2);
        }
    }
}
