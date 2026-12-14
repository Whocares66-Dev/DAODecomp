#pragma once

#include "EC/Cutscene/Actor.h"
#include "EC/Cutscene/Curve.h"
namespace ECBase
{
class ECString;
}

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
    Actor *actor;
    bool firstFrame;
    ECBase::ECDynArray<Curve *> curves;
    Curve *&CurveAt(unsigned int i)
    {
        return curves[i];
    }
};
} // namespace Cutscene
} // namespace EC

typedef std::vector<EC::Cutscene::Curve *> CurveVector;
