#include <xmmintrin.h>
// SubAction.h currently exposes only the save/flag subset of CDataArrays.
// Supplement its member declarations without replacing its definition or layout.
namespace Math { struct Vector4f; }
#define DefineSaveStruct(parameter) DefineSaveStruct(parameter); \
    int GetInteger(unsigned int index); \
    float GetFloat(unsigned int index); \
    int GetObject(unsigned int index); \
    void SetVector(unsigned int index, Math::Vector4f *value); \
    void SetFloat(unsigned int index, float v)
#include "SubAction.h"
#undef DefineSaveStruct

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
};
}
struct Vec4f;
class CCArea;
class CCCreatureStats {
public:
    void CheckModalAbilities(char autoCancel, unsigned int ability, char shapechange);
};
namespace SmartData {
class Attribute {
public:
    CCCreatureStats *Get();
};
}
class CCObject {
public:
    CCArea *Area();
};
class CCCreature : public CCObject {
public:
    int pad0[0x47];
    SmartData::Attribute attrAt4;
    char pad1[0x120 - 0x4 - 0x4 - 0x11c + 0x11c - 0x11c + 0x11c];
};
struct Target {
    int pad0;
    SmartData::Attribute attr;
    char pad1[0x120 - 8];
    float x, y, z;
};
struct Creature {
    char pad0[0x120];
    float x, y, z;
    char pad1[0x7c4 - 0x12c];
    SmartData::Attribute stats;
    char pad2[0xcec - 0x7c4 - 4];
    int approachTimer;
    bool approachTimerActive;
};
class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};
extern CClientExoApp *g_clientExoApp;
namespace Combat {
unsigned char LineOfSight(void *a, void *b, CCCreatureStats *c, int d);
}
namespace SubActions {
int __cdecl WithinBand(Vec4f *a, Vec4f *b, float p3, float p4);
}
struct Owner {
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual void vC();
    virtual void *Get();
};

class CSSubActionHandler {
public:
    bool HasCreatureAndSubAction(void *creature, void *subAction);
    static bool __stdcall HasData(void *data, void *creature);
    void ClampRangeFloats(void *data);
    void SetWeaponState(void *creature, int mode, unsigned char overlay);
    bool ApproachGoalMoved(void *creature, void *subAction, void *controller);
    bool ApproachTargetValid(void *target, void *creature, float distance, int allowDead);
    bool ApproachTimedOut(void *creature, void *data);
    bool SetApproachGoal(void *creature, CDataArrays *arrays, void *param3);
    int MoveUpdate(void *creature, void *data, float f, int i);
    int ApproachRanged(void *subAction, Owner *owner);
};

__declspec(noinline) bool CSSubActionHandler::HasCreatureAndSubAction(void *creature, void *subAction)
{
    if (creature == 0)
        return false;
    return subAction != 0 ? true : false;
}

// FUNCTION: 0x007AA200
int CSSubActionHandler::ApproachRanged(void *subAction, Owner *owner)
{
    float zero = 0.0f;
    Creature *c = (Creature *)owner->Get();
    if (!HasCreatureAndSubAction(c, subAction)) {
        return -3;
    }
    CDataArrays *d = ((SubAction *)subAction)->data;
    if (!HasData(d, c)) {
        return -3;
    }
    Target *t = (Target *)g_clientExoApp->GetObjectById(d->GetObject(0));
    float dist = d->GetFloat(4);
    int dead = d->GetFlag(0xd);
    if (!ApproachTargetValid(t, c, dist, dead)) {
        return -7;
    }
    CCArea *area = ((CCObject *)c)->Area();
    if (!area) {
        return -3;
    }
    Math::Vector4f tp;
    float *tpos = &t->x;
    tp.x = tpos[0];
    tp.y = tpos[1];
    tp.z = tpos[2];
    d->SetVector(0, &tp);
    if (d->GetFlag(0) == 0) {
        float tm = d->GetFloat(5);
        if (tm > zero) {
            int v = (int)(tm * 1000.0);
            c->approachTimer = v;
            c->approachTimerActive = v > 0;
        }
        Math::Vector4f cp;
        cp.x = c->x;
        cp.y = c->y;
        cp.z = c->z;
        d->SetVector(2, &cp);
        d->SetVector(1, &tp);
        d->SetVector(3, &tp);
        ClampRangeFloats(d);
        double rd = (zero > ((double)d->GetFloat(0) - d->GetFloat(1))) ? (double)zero : ((double)d->GetFloat(0) - d->GetFloat(1));
        float r = (float)rd;
        d->SetFloat(2, r);
        int mode = d->GetInteger(2);
        int los = 1;
        if (d->GetFlag(7)) {
            CCCreatureStats *ts = t->attr.Get();
            los = Combat::LineOfSight(c, t, ts, 0);
        }
        bool z4 = d->GetFloat(4) == 0.0f;
        unsigned char band = SubActions::WithinBand((Vec4f *)&cp, (Vec4f *)tpos, d->GetFloat(0), d->GetFloat(1));
        if ((z4 & band) && los) {
            return 1;
        }
        SetWeaponState(c, mode, 1);
        c->stats.Get()->CheckModalAbilities(1, 0, 0);
        if (!SetApproachGoal(c, d, area)) {
            return -4;
        }
    } else {
        if (d->GetFlag(5) == 0 && ApproachGoalMoved(c, d, (char *)c + 0xa30)) {
            d->SetVector(3, &tp);
            d->SetVector(1, &tp);
            if (!SetApproachGoal(c, d, area)) {
                return -4;
            }
        }
        if (ApproachTimedOut(c, d)) {
            return -10;
        }
    }
    return MoveUpdate(c, d, 0.05f, 7);
}
