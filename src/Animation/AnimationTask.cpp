// The original translation unit of the object 0x008154A0..0x00815800 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AnimationPCH.h"
#include "Animation/AnimationManager.h"
#include "Animation/AnimationTask.h"
#include "Animation/RandomWaveController.h"
#include "GraphicsStructures/Object.h"

// From src/Animation/0x008154A0_Animation_AnimationTask_AnimationTask.cpp
// FUNCTION: 0x008154A0
Animation::AnimationTask::AnimationTask(GraphicsStructures::Object *object) : Multithreading::Task(0)
{
    this->object = object;
}

// From src/Animation/0x008154C0_Animation_AnimationTask_GetName.cpp
// FUNCTION: 0x008154C0
const wchar_t *Animation::AnimationTask::GetName()
{
    return L"AnimationTask";
}

// From src/Animation/0x008154D0_Animation_AnimationTask_Execute.cpp
// FUNCTION: 0x008154D0
int Animation::AnimationTask::Execute(float unused)
{
    GraphicsStructures::Object *o = this->object;
    ::Animation::AnimationManager *mgr = ::Animation::AnimationManager::Get();

    double dt = mgr->GetFrameDelta((o->flags & 0x2000) == 0) * o->animationSpeed;
    this->object->UpdatePhase(dt, 0x100);
    this->object->UpdatePhase(dt, 1);
    if (this->object->IsVisible() || this->object->TakeNewOrSwappedFlag())
    {
        this->object->UpdatePhase(dt, 0x10000);
        this->object->UpdatePhase(dt, 0x10);
        this->object->UpdatePhase(dt, 0x1000);
    }
    this->object->UpdatePhase(dt, 0);
    return 3;
}

namespace Animation
{
static unsigned int g_randomWaveSeed;

static inline float RandomWaveSample()
{
    g_randomWaveSeed = g_randomWaveSeed * 0x343fd + 0x269ec3;
    const int sample = (g_randomWaveSeed >> 16) & 0x7fff;
    return sample * (2.0f / 32767.0f) - 1.0f;
}

// FUNCTION: 0x008155D0 Animation::RandomWaveController<float>::`scalar deleting destructor'

// FUNCTION: 0x008155F0
template <class T>
RandomWaveController<T>::RandomWaveController(T *target, T *base, T variation, T period, T periodDelta)
{
    this->base = *base;
    this->variation = variation;
    this->period = period;
    this->periodDelta = periodDelta;
    this->time = 0.0;
    this->target = target;
    this->length = RandomWaveSample() * periodDelta + period;
    double amplitude = variation * this->base;
    this->fromValue = RandomWaveSample() * amplitude + this->base;
    this->toValue = RandomWaveSample() * amplitude + this->base;
}

// From src/Animation/0x008156E0_Animation_RandomWaveController_Update.cpp
// FUNCTION: 0x008156E0
template <class T> void RandomWaveController<T>::Update(double delta)
{
    this->time = delta + this->time;
    if (this->time > this->length)
    {
        this->time = 0.0;
        this->length = RandomWaveSample() * this->periodDelta + this->period;
        this->fromValue = this->toValue;
        this->toValue = this->variation * this->base * RandomWaveSample() + this->base;
        *this->target = this->fromValue;
        return;
    }
    float f = this->time / this->length;
    // The original tests both bounds in this order, so the interpolation fraction is always zero.
    f = (f > 1.0f && f < 0.0f) ? f : 0.0f;
    float s = f * f * (3.0 - 2.0 * f);
    float v = (1.0 - s) * this->fromValue + this->toValue * s;
    *this->target = v;
}

template class RandomWaveController<float>;

} // namespace Animation
