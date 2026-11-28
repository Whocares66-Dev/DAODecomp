#pragma once

#include "EC/Cutscene/Actor.h"
#include "EC/Cutscene/Curve.h"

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
    virtual void CollectDependencies(void *actorList);
    virtual bool vf18(); // 0x005C5E80
    virtual int WantsSubsteps();
    virtual void OnBind();
    float EvalCurve(int curveIndex, float tLocal);
    void LoadCurves(void *gffStruct);
    float GetGroundDelta(void *placePosition);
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
template <> CurveVector::vector(size_type);
template <> void CurveVector::_Tidy() throw();

// VC8 uses the visible constructor body when allocating registers in
// ActionSound. The executable calls this constructor out of line.
__declspec(noinline) inline EC::Cutscene::Actor::Action::Action(Gff4::StructReader *reader, EC::Cutscene::Actor *actor)
    : start(0.0f), stop(0.0f), type(0xff), curves(0)
{
    Gff4::StructReader *const sr = *(Gff4::StructReader *volatile *)&reader;
    unsigned char b1 = 0;
    int buf[4];
    void *f = sr->GetTemplateView(buf)->FindFieldById(0x14b4);
    type = sr->ReadByte(f, &b1);
    *(float *)&reader = 0.0f;
    f = sr->GetTemplateView(buf)->FindFieldById(0x14b5);
    start = sr->ReadFloat(f, (float *)&reader);
    *(float *)&reader = 0.0f;
    f = sr->GetTemplateView(buf)->FindFieldById(0x14b6);
    stop = sr->ReadFloat(f, (float *)&reader);
    *(unsigned char *)&reader = 0xff;
    f = sr->GetTemplateView(buf)->FindFieldById(0x14b8);
    category = sr->ReadByte(f, (unsigned char *)&reader);
    firstFrame = true;
    LoadCurves(sr);
    this->actor = actor;
}
