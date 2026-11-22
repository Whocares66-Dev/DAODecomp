// Complete locally used methods without duplicating other sources' supplements.
#define Equals(a, b) Equals(a, b); void* FromHomogeneous(void* v)
#define Cross(out, a, b) Cross(out, a, b); void* NormalizedW(float* source); static void* __cdecl AddHomogeneous(void* result, void* lhs, void* rhs)
#include "Quaternion.h"
#undef Cross
#undef Equals
namespace EC { namespace Cutscene { class Actor; } }
typedef Quaternion LinkQuaternion;
#define SnapToWalkmesh(arg) SnapToWalkmesh(arg); class ModelHandle; class HookItem; class ActionLinkToActor; void* GetModelHandle(); float* GetStageLocalPosition(float*); float* GetStageLocalOrientation(float*); void SetModelPlace(Math::Vector4f*, unsigned char); void SetOrientation(const LinkQuaternion&, bool)
#define stageOrientation stageOrientation; EC::Cutscene::Actor* FindActorById(int)
#define resize(arg) resize(arg); void* begin(void*)
#define Vec4 CutsceneStageVector
#define Quaternion CutsceneRotationHelper
#include "EC/Cutscene/Actor/Action.h"
#undef Quaternion
#undef Vec4
#undef resize
#undef stageOrientation
#undef SnapToWalkmesh

// Proven Actor fields used by this action; the shared owner is still partial.
struct ActorLinkFields {
    int pad0[0xe0 / 4];
    Math::Vector4f originPos;
    Quaternion originOri;
    int unk100[8];
    unsigned char flag120;
    unsigned char pad121[15];
    Math::Vector4f clipTravelPosition;
    Quaternion clipTravelOrientation;
};
__forceinline void* operator new(unsigned int, Quaternion* p) { return p; }

namespace std {

struct wstring {

    int pad[7];

    wstring& operator=(const wstring& o);

};

}

class C2DASource {

public:

    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C();

    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();

    virtual void GetStringByRowId(int row, unsigned id, std::wstring* out);

};

class GdaStore {

public:

    C2DASource* FindTable(unsigned int tableId);

};

class CRules {

public:

    int pad0;

    GdaStore* gdaStore;

};

extern CRules* g_rules;

namespace GraphicsStructures {

class CrustHookMap {

public:

    void** FindSlot(unsigned int hookId);

};

}

namespace std {

template <class T> struct _Vector_const_iterator {

    void** operator*();

};

}

namespace EC { namespace Cutscene {

class Actor::HookItem {

public:

    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C();

    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();

    virtual void v20(); virtual void v24();

    virtual std::wstring* GetName();

};

class Actor::ModelHandle {

public:

    virtual void vf00();

    virtual void vf04();

    virtual void vf08();

    virtual void vf0C();

    virtual int vf10(void* a);

    virtual void vf14(void* a);

    virtual void vf18();

    virtual void vf1C();

    virtual void vf20();

    virtual void vf24();

    virtual int vf28();

    virtual void vf2C();

    virtual void vf30();

    virtual void vf34();

    virtual void vf38();

    virtual void vf3C();

    virtual void vf40();

    virtual void vf44();

    virtual void vf48();

    virtual ModelHandle* vf4C();

    virtual void vf50();

    virtual void vf54();

    virtual void vf58();

    virtual void vf5C();

    virtual void vf60();

    virtual void vf64();

    virtual int vf68();

    virtual void* vf6C();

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

    virtual void vfF0(ModelHandle* b, ModelHandle* c, int x, const Math::Vector4f* position, const Quaternion* orientation);

    virtual void vfF4();

    virtual void vfF8(void* h);

};

class Actor::ActionLinkToActor : public Actor::Action {

public:

    virtual ~ActionLinkToActor();

    virtual void Update(float dt, float tLocal);

private:

    int actorId;           // +0x28

    int name[5];     // +0x2c

    int field40;

    int pad44;

    bool flag48;

    bool flag49;

    int field4C;

};

// FUNCTION: 0x007D3CF0

void Actor::ActionLinkToActor::Update(float dt, float tLocal)

{

    struct { ModelHandle* self; Actor* target; } models;

    Actor* target = (Actor*)actor->player->FindActorById(actorId);

    if (target == 0)

        return;

    if (field40 == 0 && field4C != -1) {

        if (flag49) {

            ModelHandle* m = (ModelHandle*)target->GetModelHandle();

            if (m != 0) {

                GraphicsStructures::CrustHookMap* map = (GraphicsStructures::CrustHookMap*)m->vf6C();

                if (map != 0) {

                    void** slot = map->FindSlot(field4C);

                    if (*slot != 0) {

                        int it;

                        std::vector<int>* v = (std::vector<int>*)*slot;

                        void* b = v->begin(&it);

                        void** e = ((std::_Vector_const_iterator<int>*)b)->operator*();

                        HookItem* h = (HookItem*)*e;

                        ((std::wstring*)name)->operator=(*h->GetName());

                    }

                }

            }

        } else {

            C2DASource* t = g_rules->gdaStore->FindTable(0x5b);

            if (t != 0)

                t->GetStringByRowId(field4C, 0x90028895, (std::wstring*)name);

        }

    }

    models.self = (ModelHandle*)actor->GetModelHandle();

    ModelHandle* b = 0;

    ModelHandle* c = 0;

    ModelHandle* th = (ModelHandle*)target->GetModelHandle();

    target = (Actor*)th;

    if (th != 0 && th->vf4C() != 0) {

        b = th->vf4C();

        if (field40 == 0)

            c = (ModelHandle*)b->vf68();

        else

            c = (ModelHandle*)b->vf10(&name);

    }

    if (models.self != 0 && c != 0) {

        if (flag48) {

            struct { Quaternion rot; Quaternion ori; } rotations;

            Quaternion conj;

            Math::Vector4f pos;

            {

                Actor* a = actor;

                

                __declspec(align(16)) Math::Vector4f d;

                __declspec(align(16)) Math::Vector4f stagePos;

                __m128 p0 = _mm_load_ps(a->GetStageLocalPosition(&stagePos.x));

                __m128 p1 = _mm_load_ps(&reinterpret_cast<ActorLinkFields*>(a)->originPos.x);

                _mm_store_ps(&d.x, _mm_sub_ps(p0, p1));

                float* r = (float*)Quaternion::RotateVector((Vector3*)&rotations.rot, reinterpret_cast<ActorLinkFields*>(actor)->originOri.Conjugate(&conj), (Vector3*)&d);

                pos.x = r[0];

                pos.y = r[1];

                pos.z = r[2];

                pos.w = 1.0f;

            }

            new (&rotations.ori) Quaternion(Quaternion::Multiply(*reinterpret_cast<ActorLinkFields*>(actor)->originOri.Conjugate(&conj), *(Quaternion*)actor->GetStageLocalOrientation(&rotations.rot.x)));

            models.self->vfF0(b, c, c->vf28(), &pos, &rotations.ori);

            if (actor->player->state == 5) {

                b->vf0C();

                Math::Vector4f p;

                p.x = 0; p.y = 0; p.z = 0; p.w = 1.0f;

                Quaternion q;

                q.x = 0; q.y = 0; q.z = 0; q.w = 1.0f;

                c->vf10(&p);

                c->vf14(&q);

                { Quaternion tmp3;

                actor->SetModelPlace((Math::Vector4f*)((Vector3*)&tmp3)->FromHomogeneous(Math::Vector4f::AddHomogeneous(&conj, &p, Quaternion::RotateVector4((Vec4*)&rotations.rot, &q, (Vec4*)&pos))), 1); }

                actor->SetOrientation(Quaternion::Multiply(q, rotations.ori), true);

                reinterpret_cast<ActorLinkFields*>(actor)->flag120 = 1;

                reinterpret_cast<ActorLinkFields*>(actor)->clipTravelPosition.NormalizedW(&p.x);

                Actor* a = actor;

                reinterpret_cast<ActorLinkFields*>(a)->clipTravelOrientation = q;

            }

        } else {

            models.self->vfF0(b, c, c->vf28(), 0, 0);

        }

        if (tLocal >= stop - start)

            models.self->vfF8(c);

    }

}

}

}

