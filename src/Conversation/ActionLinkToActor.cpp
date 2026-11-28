#include "EC/Cutscene/Actor/ActionLinkToActor.h"

namespace std
{
template <> void list<void *>::push_back(void *const &);
}

// Proven Actor fields used by this action; the shared owner is still partial.
struct ActorLinkFields
{
    int pad0[0xe0 / 4];
    Math::Vector4f originPos;
    Quaternion originOri;
    int unk100[8];
    unsigned char flag120;
    unsigned char pad121[15];
    Math::Vector4f clipTravelPosition;
    Quaternion clipTravelOrientation;
};
__forceinline void *operator new(unsigned int, Quaternion *p)
{
    return p;
}
extern CRules *g_rules;
#include "GraphicsStructures/CrustHookMap.h"

typedef std::vector<void *> HookList;
template <> HookList::const_iterator HookList::begin() const;
template <> HookList::const_reference HookList::const_iterator::operator*() const;
namespace EC
{
namespace Cutscene
{
class Actor::HookItem
{
  public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual ECBase::ECString *GetName();
};
class Actor::ModelHandle
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual int vf10(void *a);
    virtual void vf14(void *a);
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
    virtual ModelHandle *vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual int vf68();
    virtual void *vf6C();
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
    virtual void vfF0(ModelHandle *b, ModelHandle *c, int x, const Math::Vector4f *position,
                      const Quaternion *orientation);
    virtual void vfF4();
    virtual void vfF8(void *h);
};
// FUNCTION: 0x007D1150
void Actor::ActionLinkToActor::Unlink()
{
    Actor *target = (Actor *)actor->player->FindActorById(actorId);
    if (target != 0)
    {
        ModelHandle *self = (ModelHandle *)actor->GetModelHandle();
        ModelHandle *other = (ModelHandle *)target->GetModelHandle();
        int r = 0;
        if (other != 0 && other->vf4C() != 0)
        {
            if (*reinterpret_cast<const unsigned int *>(reinterpret_cast<const char *>(&name) + 0x14) == 0)
            {
                r = other->vf4C()->vf68();
            }
            else
            {
                r = other->vf4C()->vf10((void *)&name);
            }
        }
        if (self != 0 && r != 0)
        {
            self->vfF8((void *)r);
        }
    }
}
// FUNCTION: 0x007D35F0
void Actor::ActionLinkToActor::Reset()
{
    Unlink();
}
// FUNCTION: 0x007D3CF0
void Actor::ActionLinkToActor::Update(float dt, float tLocal)
{
    struct
    {
        ModelHandle *self;
        Actor *target;
    } models;
    Actor *target = (Actor *)actor->player->FindActorById(actorId);
    if (target == 0)
        return;
    if (*reinterpret_cast<const unsigned int *>(reinterpret_cast<const char *>(&name) + 0x14) == 0 && field4C != -1)
    {
        if (flag49)
        {
            ModelHandle *m = (ModelHandle *)target->GetModelHandle();
            if (m != 0)
            {
                GraphicsStructures::CrustHookMap *map = (GraphicsStructures::CrustHookMap *)m->vf6C();
                if (map != 0)
                {
                    void **slot = map->FindSlot(field4C);
                    if (*slot != 0)
                    {
                        const HookList *hooks = static_cast<const HookList *>(*slot);
                        HookItem *h = static_cast<HookItem *>(*hooks->begin());
                        name.operator=(*h->GetName());
                    }
                }
            }
        }
        else
        {
            C2DASource *t = g_rules->gdaStore->FindTable(0x5b);
            if (t != 0)
                t->GetStringByRowId(field4C, 0x90028895, &name);
        }
    }
    models.self = (ModelHandle *)actor->GetModelHandle();
    ModelHandle *b = 0;
    ModelHandle *c = 0;
    ModelHandle *th = (ModelHandle *)target->GetModelHandle();
    target = (Actor *)th;
    if (th != 0 && th->vf4C() != 0)
    {
        b = th->vf4C();
        if (*reinterpret_cast<const unsigned int *>(reinterpret_cast<const char *>(&name) + 0x14) == 0)
            c = (ModelHandle *)b->vf68();
        else
            c = (ModelHandle *)b->vf10(&name);
    }
    if (models.self != 0 && c != 0)
    {
        if (flag48)
        {
            struct
            {
                Quaternion rot;
                Quaternion ori;
            } rotations;
            Quaternion conj;
            Math::Vector4f pos;
            {
                Actor *a = actor;
                __declspec(align(16)) Math::Vector4f d;
                __declspec(align(16)) Math::Vector4f stagePos;
                __m128 p0 = _mm_load_ps(a->GetStageLocalPosition(&stagePos.x));
                __m128 p1 = _mm_load_ps(&reinterpret_cast<ActorLinkFields *>(a)->originPos.x);
                _mm_store_ps(&d.x, _mm_sub_ps(p0, p1));
                float *r = (float *)Quaternion::RotateVector(
                    (Vector3 *)&rotations.rot, reinterpret_cast<ActorLinkFields *>(actor)->originOri.Conjugate(&conj),
                    (Vector3 *)&d);
                pos.x = r[0];
                pos.y = r[1];
                pos.z = r[2];
                pos.w = 1.0f;
            }
            Quaternion::Multiply(&rotations.ori,
                                 *reinterpret_cast<ActorLinkFields *>(actor)->originOri.Conjugate(&conj),
                                 *(Quaternion *)actor->GetStageLocalOrientation(&rotations.rot.x));
            models.self->vfF0(b, c, c->vf28(), &pos, &rotations.ori);
            if (actor->player->state == 5)
            {
                b->vf0C();
                Math::Vector4f p;
                p.x = 0;
                p.y = 0;
                p.z = 0;
                p.w = 1.0f;
                Quaternion q;
                q.x = 0;
                q.y = 0;
                q.z = 0;
                q.w = 1.0f;
                c->vf10(&p);
                c->vf14(&q);
                {
                    Quaternion tmp3;
                    actor->SetModelPlace((Math::Vector4f *)((Vector3 *)&tmp3)
                                             ->FromHomogeneous(Math::Vector4f::AddHomogeneous(
                                                 (Math::Vector4f *)&conj, &p,
                                                 (Math::Vector4f *)Quaternion::RotateVector4(
                                                     (Math::Float4 *)&rotations.rot, &q, (Math::Float4 *)&pos))),
                                         1);
                }
                {
                    Quaternion product;
                    actor->SetOrientation(*Quaternion::Multiply(&product, q, rotations.ori), true);
                }
                reinterpret_cast<ActorLinkFields *>(actor)->flag120 = 1;
                reinterpret_cast<ActorLinkFields *>(actor)->clipTravelPosition.NormalizedW(&p.x);
                Actor *a = actor;
                reinterpret_cast<ActorLinkFields *>(a)->clipTravelOrientation = q;
            }
        }
        else
        {
            models.self->vfF0(b, c, c->vf28(), 0, 0);
        }
        if (tLocal >= stop - start)
            models.self->vfF8(c);
    }
}
// FUNCTION: 0x007D7210
void Actor::ActionLinkToActor::CollectDependencies(void *actorList)
{
    void *found = actor->player->FindActorById(actorId);
    if (found != 0)
    {
        static_cast<std::list<void *> *>(actorList)->push_back(found);
    }
}
// FUNCTION: 0x007D9660
Actor::ActionLinkToActor::~ActionLinkToActor()
{
    Unlink();
}
} // namespace Cutscene
} // namespace EC
// FUNCTION: 0x007DB900
EC::Cutscene::Actor::ActionLinkToActor::ActionLinkToActor(Gff4::StructReader *gffStruct, Actor *actor)
    : Action(gffStruct, actor)
{
    int buf[4];
    Gff4::StructReader *reader = gffStruct;
    actor = 0;
    void *field = ((Gff4::TemplateView *)reader->GetTemplateView(buf))->FindFieldById(0x15fe);
    actorId = reader->ReadDword((unsigned int *)field, (unsigned int *)&actor);
    actor = 0;
    field = ((Gff4::TemplateView *)reader->GetTemplateView(buf))->FindFieldById(0x15ff);
    field4C = reader->ReadDword((unsigned int *)field, (unsigned int *)&actor);
    *(unsigned char *)&actor = 0;
    field = ((Gff4::TemplateView *)reader->GetTemplateView(buf))->FindFieldById(0x1604);
    flag49 = reader->ReadByte(field, (unsigned char *)&actor) != 0;
    *(unsigned char *)&actor = 0;
    field = ((Gff4::TemplateView *)reader->GetTemplateView(buf))->FindFieldById(0x1605);
    flag48 = reader->ReadByte(field, (unsigned char *)&actor) != 0;
}
