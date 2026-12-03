#include "EC/Cutscene/Actor/Action.h"
#include "Gff4/StructReader.h"
#include "Gff4/ListReader.h" // verified class header (tools/adopt.py)

namespace
{
class CurveListReader : public Gff4::ListReader
{
  public:
    ~CurveListReader()
    {
    }
    unsigned int Count() const
    {
        return first ? *first : 0;
    }
};
} // namespace

template __declspec(noinline) void CurveVector::resize(size_type);

// From src/Conversation/0x007D9040_EC_Cutscene_Actor_Action_Action.cpp
// FUNCTION: 0x007D9040
EC::Cutscene::Actor::Action::~Action()
{
    curves.DeleteAll(false);
}

// From src/Conversation/0x007D90A0_EC_Cutscene_Actor_Action_LoadCurves.cpp
// FUNCTION: 0x007D90A0
void EC::Cutscene::Actor::Action::LoadCurves(void *gffStruct)
{
    Gff4::StructReader *reader = (Gff4::StructReader *)gffStruct;
    ::CurveListReader list;
    struct
    {
        int a, b, c, d;
    } view;
    reader->ReadList(&list, ((Gff4::TemplateView *)reader->GetTemplateView(&view))->FindFieldById(0x14b7));
    curves.resize(list.Count());
    for (unsigned int i = 0; i < list.Count(); ++i)
    {
        CurveAt(i) = new Curve(&list.GetStructElement(i));
    }
}

// From src/Conversation/0x007DA530_EC_Cutscene_Actor_Action_Action.cpp
// FUNCTION: 0x007DA530 EC::Cutscene::Actor::Action::Action
// Emit the out-of-line constructor in the standalone class object.
void ConstructCutsceneAction(void *storage, Gff4::StructReader *reader, EC::Cutscene::Actor *actor)
{
    new (storage) EC::Cutscene::Actor::Action(reader, actor);
}

// From src/Conversation/0x007DC890_EC_Cutscene_Actor_Action_GetGroundDelta.cpp
// FUNCTION: 0x007DC890
float EC::Cutscene::Actor::Action::GetGroundDelta(void *placePosition)
{
    Math::Vector4f *sp = &actor->player->stagePosition;
    AxisVector3 place;
    AxisVector3 rot;
    Vector3 *pp = (Vector3 *)actor->GetStagePlacePosition(&place, placePosition);
    Math::Vector4f *r =
        (Math::Vector4f *)Quaternion::RotateVector((Vector3 *)&rot, &actor->player->stageOrientation, pp);
    *(__m128 *)&place = _mm_add_ps(r->v, sp->v);
    rot.x = place.x;
    rot.y = place.y;
    rot.z = place.z;
    if (actor->SnapToWalkmesh(&rot.x))
    {
        return rot.z - place.z;
    }
    return 0.0f;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
int EC::Cutscene::Actor::Action::WantsSubsteps()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool EC::Cutscene::Actor::Action::vf18()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void EC::Cutscene::Actor::Action::Update(float,float)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void EC::Cutscene::Actor::Action::CollectDependencies(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void EC::Cutscene::Actor::Action::SetPaused(bool)
{}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void EC::Cutscene::Actor::Action::OnBind()
{}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void EC::Cutscene::Actor::Action::Reset()
{}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void EC::Cutscene::Actor::Action::Stop()
{}
