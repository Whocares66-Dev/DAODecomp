#pragma once

#include "EC/Cutscene/Actor.h"
#include "EC/Cutscene/Curve.h"
namespace ECBase { class ECString; }

namespace EC
{
namespace Cutscene
{
class Actor::Action
{
  public:
    Action(Gff4::StructReader *reader, Actor *actor);
    virtual ~Action();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void Stop();
    virtual void SetPaused(bool paused);
    virtual void CollectDependencies(Core::ListQueue<Actor *> &actorList);
    virtual bool vf18(); // 0x005C5E80
    virtual bool WantsSubsteps();
    virtual void OnBind();
    float EvalCurve(int curveIndex, float tLocal);
    void LoadCurves(Gff4::StructReader *gffStruct);
    float GetGroundDelta(ECBase::ECString *placePosition);
    float start, stop;
    unsigned char type, category;
    unsigned short pad0E;
    Actor *actor;
    bool firstFrame;
    char pad15[3];
    ECBase::ECDynArray<Curve *> curves;
    __forceinline Curve *&CurveAt(unsigned int i)
    {
        return curves[i];
    }
};
} // namespace Cutscene
} // namespace EC

typedef std::vector<EC::Cutscene::Curve *> CurveVector;

// VC8 uses the visible constructor body when allocating registers in
// ActionSound. The executable calls this constructor out of line.
__declspec(noinline) inline EC::Cutscene::Actor::Action::Action(Gff4::StructReader *reader, EC::Cutscene::Actor *actor)
    : start(0.0f), stop(0.0f), type(0xff), curves(0)
{
    unsigned char typeDefault = 0;
    Gff4::TemplateView buf;
    Gff4::Field *f = reader->GetTemplateView(&buf)->FindFieldById(0x14b4);
    type = reader->ReadByte(f, &typeDefault);
    {
        float startDefault = 0.0f;
        f = reader->GetTemplateView(&buf)->FindFieldById(0x14b5);
        start = reader->ReadFloat(f, &startDefault);
    }
    {
        float stopDefault = 0.0f;
        f = reader->GetTemplateView(&buf)->FindFieldById(0x14b6);
        stop = reader->ReadFloat(f, &stopDefault);
    }
    {
        unsigned char categoryDefault = 0xff;
        f = reader->GetTemplateView(&buf)->FindFieldById(0x14b8);
        category = reader->ReadByte(f, &categoryDefault);
    }
    firstFrame = true;
    LoadCurves(reader);
    this->actor = actor;
}
