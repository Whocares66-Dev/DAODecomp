#include <xmmintrin.h>
#include <intrin.h>
#include "CSubActionController.h"

#pragma intrinsic(_ReadWriteBarrier)

namespace SmartData {
template<class T> class Attribute {
public:
    int pad0[3];
    T value;
    T Get();
};
}

class __declspec(align(16)) Vector3 {
public:
    float x, y, z, w;
    static void Normalized(Vector3* out, const Vector3* v);
    static float Dot3(const float* left, const float* right);
};

class CDataArrays {
public:
    virtual ~CDataArrays();
    virtual bool Equals(const void*);
    virtual bool NotEquals(unsigned);
    unsigned GetObject(unsigned index);
    int GetInteger(unsigned index);
    void SetInteger(int index, int value);
    int unk4[7];
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int type;
    unsigned creator;
    unsigned target;
    int pad2C[9];
};

class CCCreature;
class CCObject;
class CCPlaceable;

class CGameObject {
public:
    virtual ~CGameObject();
    virtual void SetId(int id);
    virtual void vf08();
    virtual void vf0C();
    virtual CCCreature* AsCreature();
    virtual void vf14();
    virtual CCObject* AsObject();
    virtual void vf1C();
    virtual void vf20();
    virtual CCPlaceable* AsPlaceable();

    SmartData::Attribute<unsigned> objectId;
    unsigned char objectType;
};

class CCObject : public CGameObject {
public:
    char pad18[0x120 - 0x18];
    float position[4];
    float facing[4];
    int ForScript_IsDead();
    int IsEventEnabled(unsigned eventType);
};

class CCPlaceable : public CCObject {
public:
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual short GetAction(unsigned index);

    char pad140[0x600 - 0x140];
    int isBodyBag;
    char pad604[0x628 - 0x604];
    int trapFlag;
    char pad62C[0x664 - 0x62C];
    unsigned lootableObjectId;
    char pad668[0x68C - 0x668];
    unsigned short action;
    bool IsInventoryEmpty();
};

class CCCreature : public CCObject {
public:
    void MoveLootToBag(CCPlaceable* bag);
};

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, unsigned source, unsigned target, int type, CScriptEvent* event);
};

class CClientExoApp {
public:
    char pad0[0x1AC];
    AIMaster* aiMaster;
    CGameObject* GetGameObjectById(unsigned id);
    CCCreature* GetCreatureById(unsigned id);
};

extern CClientExoApp* g_clientExoApp;

class Combat {
public:
    static bool LineOfSight(CCObject* actor, CCObject* target, unsigned targetId, int flags);
};

class SubAction {
public:
    int pad0[7];
    CDataArrays* data;
};

class CSSubActionHandler : public CSubActionController {
public:
    int UseObject(SubAction* subAction, CCObject* owner);
};

// FUNCTION: 0x007A78F0
int CSSubActionHandler::UseObject(SubAction* subAction, CCObject* owner)
{
    CScriptEvent* event;
    CCObject* actor = owner;
    CDataArrays* data = subAction->data;
    unsigned id = data->GetObject(0);
    CGameObject* obj = g_clientExoApp->GetGameObjectById(id);
    if (!obj || !obj->AsObject() || !actor)
        return -3;

    CCObject* target = obj->AsObject();
    CCPlaceable* placeable = target->AsPlaceable();
    if (obj->AsObject()->ForScript_IsDead() == 1 &&
        (!placeable || placeable->IsInventoryEmpty()))
        return -3;

    unsigned targetId = target->objectId.Get();
    if (!Combat::LineOfSight(actor, target, targetId, 0))
        return -1;

    if (target->objectType == 10) {
        if (placeable->isBodyBag) {
            CClientExoApp* app = g_clientExoApp;
            unsigned lootableId = placeable->lootableObjectId;
            CCCreature* creature = app->GetCreatureById(lootableId);
            if (creature)
                creature->MoveLootToBag(placeable);
        }

        unsigned short action = (unsigned short)data->GetInteger(0);
        _ReadWriteBarrier();
        if (action != (unsigned short)placeable->GetAction(0) &&
            action != (unsigned short)placeable->GetAction(1))
            return -1;
        placeable->action = action;

        if (actor->objectType == 6 && placeable->trapFlag == 1) {
            if (placeable->IsEventEnabled(0x10) == 1) {
                CCCreature* creator = actor->AsCreature();
                event = new CScriptEvent;
                event->type = 0x10;
                event->creator = creator->objectId.Get();
                g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, creator->objectId.Get(), id, 10, event);
            }
            return 1;
        }

        if (placeable->IsEventEnabled(0x0E) == 1) {
            Vector3 delta, direction;
            __m128 actorPosition = _mm_load_ps(actor->position);
            __m128 targetPosition = _mm_load_ps(placeable->position);
            *(__m128*)&delta = _mm_sub_ps(actorPosition, targetPosition);
            Vector3::Normalized(&direction, &delta);
            int side = Vector3::Dot3(placeable->facing, &direction.x) >= 0.0f;
            event = new CScriptEvent;
            event->type = 0x0E;
            event->creator = actor->objectId.Get();
            event->SetInteger(0, side);
            g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, actor->objectId.Get(), id, 10, event);
        }
    }
    return 1;
}
