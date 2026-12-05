// The original translation unit of the object 0x008154A0..0x00815800 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AnimationPCH.h"
#include "Animation/AnimationManager.h"
#include "Animation/AnimationTask.h"
#include "Animation/RandomWaveController.h"
#include "GraphicsStructures/Object.h"
#include "Animation/ModelAnimation.h"
#include "Animation/ModelAnimationNode.h"
#include "Clip.h"
#include "ECBase/ECDynArray.h"
#include "Gff4/Field.h"
#include "Gff4/FieldIds.h"
#include "Gff4/GenericRef.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Gff4/TemplateView.h"
#include "GraphicsStructures/ExportValue.h"
#include "MovementAnimController.h"
#include <wchar.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include "Animation/KeyTrack.h"
#include "Quaternion.h"

namespace Animation
{
extern const unsigned char g_keySizeByTarget[12];

void __cdecl DecodeRotation32(unsigned int packed, float *out);

void __cdecl DecodeRotation48(unsigned short *packed, float *out);

void __cdecl DecodeRotation64(unsigned int low, unsigned int high, float *out);

typedef Animation::KeyTrack KeyTrack;

} // namespace Animation

// From src/Animation/0x008154A0_Animation_AnimationTask_AnimationTask.cpp
// FUNCTION: 0x008154A0
Animation::AnimationTask::AnimationTask(void *object) : Multithreading::Task(0)
{
    this->object = (GraphicsStructures::Object *)object;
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

// FUNCTION: 0x008155D0 Animation::RandomWaveController<float>::`scalar deleting destructor'

// FUNCTION: 0x008155F0
template <class T>
RandomWaveController<T>::RandomWaveController(T *target, T *base, T variation, T period, T periodDelta)
{
    this->base = *base;
    unsigned int a = g_randomWaveSeed * 0x343fd + 0x269ec3;
    this->variation = variation;
    this->period = period;
    this->periodDelta = periodDelta;
    this->time = 0.0;
    this->target = target;
    int r = (a >> 16) & 0x7fff;
    a = a * 0x343fd + 0x269ec3;
    double len = (float)(r * 6.103701889514923e-05 - 1.0) * periodDelta + period;
    r = (a >> 16) & 0x7fff;
    a = a * 0x343fd + 0x269ec3;
    g_randomWaveSeed = a;
    int r3 = (a >> 16) & 0x7fff;
    this->length = len;
    double amp = (double)variation * this->base;
    this->fromValue = (float)(r * 6.103701889514923e-05 - 1.0) * amp + this->base;
    this->toValue = (float)(6.103701889514923e-05 * (float)r3 - 1.0) * amp + this->base;
}

// From src/Animation/0x008156E0_Animation_RandomWaveController_Update.cpp
// FUNCTION: 0x008156E0
template <class T> void RandomWaveController<T>::Update(double delta)
{
    this->time = delta + this->time;
    if (this->time > this->length)
    {
        unsigned int a = g_randomWaveSeed * 0x343fd + 0x269ec3;
        this->time = 0.0;
        int r1 = (a >> 16) & 0x7fff;
        a = a * 0x343fd + 0x269ec3;
        g_randomWaveSeed = a;
        int r2 = (a >> 16) & 0x7fff;
        float f1 = (float)((double)r1 * 6.103701889514923e-05 - 1.0);
        this->length = f1 * this->periodDelta + this->period;
        this->fromValue = this->toValue;
        float g = (float)(6.103701889514923e-05 * (float)r2 - 1.0);
        this->toValue = this->variation * this->base * g + this->base;
        *this->target = this->fromValue;
        return;
    }
    float f = (float)(this->time / this->length);
    f = (f > 1.0f && f < 0.0f) ? f : 0.0f;
    float s = f * f * (3.0 - 2.0 * f);
    float v = (1.0 - s) * this->fromValue + this->toValue * s;
    *this->target = v;
}

template class RandomWaveController<float>;

} // namespace Animation

// Points list at the list a struct field names, or empties it.
