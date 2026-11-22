#include "CSubActionController.h"
// Supplement CDataArrays with its four nonvirtual accessors until their
// declarations move to SubAction.h. Keep GetFlag and the layout unchanged.
#define GetFlag(indexParam) GetFlag(indexParam); \
    int GetInteger(unsigned int index); \
    int GetObject(unsigned int index); \
    void SetInteger(unsigned int index, int value); \
    void SetObject(unsigned int index, int value)
#include "SubAction.h"
#undef GetFlag
#include "EffectsHolder.h"
// Candidate for 0x007A6490 CSSubActionHandler::ShotPending.

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    char pad0[0x1c];
    int type;        // 0x20
    unsigned int creator; // 0x24
    char pad28[0x28];
};

namespace SmartData {
class Attribute {
public:
    int unk0[4];
    int Get();
};
}

class CCCreature;
class CCObject {
public:
    virtual ~CCObject();
    virtual void vf004();
    virtual void vf008();
    virtual void vf00C();
    virtual CCCreature *AsCreature();
    virtual void vf014();
    virtual void vf018();
    virtual void vf01C();
    virtual void vf020();
    virtual void vf024();
    virtual void vf028();
    virtual void vf02C();
    virtual void vf030();
    virtual void vf034();
    virtual void vf038();
    virtual void vf03C();
    virtual void vf040();
    virtual void vf044();
    virtual void vf048();
    virtual void vf04C();
    virtual void vf050();
    virtual void vf054();
    virtual void vf058();
    virtual void vf05C();
    virtual void vf060();
    virtual void vf064();
    virtual void vf068();
    virtual void vf06C();
    virtual void vf070();
    virtual void vf074();
    virtual void vf078();
    virtual void vf07C();
    virtual void vf080();
    virtual void vf084();
    virtual void vf088();
    virtual void vf08C();
    virtual void vf090();
    virtual void vf094();
    virtual void vf098();
    virtual void vf09C();
    virtual void vf0A0();
    virtual void vf0A4();
    virtual void vf0A8();
    virtual void vf0AC();
    virtual void vf0B0();
    virtual void vf0B4();
    virtual void vf0B8();
    virtual void vf0BC();
    virtual void vf0C0();
    virtual void vf0C4();
    virtual void vf0C8();
    virtual void vf0CC();
    virtual void vf0D0();
    virtual void vf0D4();
    virtual void vf0D8();
    virtual void vf0DC();
    virtual void vf0E0();
    virtual void vf0E4();
    virtual void vf0E8();
    virtual void vf0EC();
    virtual void vf0F0();
    virtual void vf0F4();
    virtual void vf0F8();
    virtual void vf0FC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual int vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15C();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16C();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void vf17C();
    virtual void vf180();
    virtual void vf184();
    virtual void vf188();
    virtual void vf18C();
    virtual void vf190();
    virtual void vf194();
    virtual void vf198();
    virtual void vf19C();
    virtual void vf1A0();
    virtual void vf1A4();
    virtual void vf1A8();
    virtual void vf1AC();
    virtual void vf1B0();
    virtual void vf1B4();
    virtual void vf1B8();
    virtual void vf1BC();
    virtual void vf1C0();
    virtual void vf1C4();
    virtual void vf1C8();
    virtual void vf1CC();
    virtual int IsDead();
    SmartData::Attribute objectId;
    int ForScript_IsDead();
    void RunEventScript(CScriptEvent **ev);
};

class CCCreature : public CCObject {
public:
    char pad14[0x5c];
    EffectsHolder holder;      // 0x70
    char pad78[0x3d4 - 0x78];
    int unk3D4;
    void *GetMainHandAttackRecord();
};

class CClientExoApp {
public:
    CCObject *GetObjectById(unsigned int id);
};

extern CClientExoApp *g_clientExoApp;

__declspec(align(16)) struct AimVec {
    float x, y, z, w;
};

class CSSubActionHandler : public CSubActionController {
public:
    int ShotPending(SubAction *subAction, CCObject *owner);
    void QueueAimFireIfSeen(CCObject *creature, CCObject *target, float *point);
};

// FUNCTION: 0x007A6490
int CSSubActionHandler::ShotPending(SubAction *subAction, CCObject *owner)
{
    CScriptEvent *ev;
    CCCreature *creature = owner->AsCreature();
    int id = subAction->data->GetObject(0);
    CCObject *target = g_clientExoApp->GetObjectById(id);
    if (creature == 0 || creature->IsDead() == 1) {
        return -3;
    }
    if (creature->holder.GetEffectsFlags() & 4) {
        return -8;
    }
    if (target == 0 || target->ForScript_IsDead() == 1) {
        return -7;
    }
    bool ready = true;
    int mode = subAction->data->GetInteger(2);
    if (mode == 0) {
        CScriptEvent *created = new CScriptEvent();
        ev = created;
        created->creator = creature->objectId.Get();
        ev->type = 0x23;
        ev->SetInteger(0, 1);
        ev->SetInteger(1, 1);
        ev->SetObject(0, (int)creature->objectId.Get());
        ev->SetObject(1, (int)((CCObject * volatile&)target)->objectId.Get());
        creature->RunEventScript(&ev);
        ready = creature->unk3D4 == 1;
    } else {
        *(int *)creature->GetMainHandAttackRecord() = mode;
    }
    if (ready) {
        CCObject *queueTarget = mode ? target : (CCObject * volatile&)target;
        AimVec aim;
        aim.x = 0.0f;
        aim.y = 0.0f;
        aim.z = 0.0f;
        QueueAimFireIfSeen(creature, queueTarget, (float *)&aim);
        return 1;
    }
    return -1;
}
