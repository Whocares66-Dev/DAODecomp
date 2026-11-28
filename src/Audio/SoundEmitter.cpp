#include "SoundEmitter.h"
#include "SoundEventInstance.h"
#include "SoundManager.h"
#include "Quaternion.h"

// FUNCTION: 0x005B76B0
void SoundEmitter::SetReverbPresetName(const ECBase::ECString &name)
{
    unsigned count = instances.size();
    for (unsigned i = 0; i < count; ++i)
        (*instances.GetOrDefault(i))->SetReverbPresetName(name);
    reverbPreset = name;
}

// FUNCTION: 0x005B7710
void SoundEmitter::FlushTransformToInstances()
{
    unsigned count = instances.size();
    for (unsigned i = 0; i < count; ++i)
    {
        SoundEventInstance *instance = *instances.GetOrDefault(i);
        if (instance && dirty)
        {
            instance->Set3DPosition(&position);
            instance->Set3DOrientation(&direction);
            instance->Set3DVelocity(&velocity);
        }
    }
    dirty = 0;
}

// FUNCTION: 0x005B8AA0
SoundEmitter::SoundEmitter() : position(0.0f, 0.0f, 0.0f), direction(0.0f, 0.0f, 0.0f), velocity(0.0f, 0.0f, 0.0f)
{
    registered = 0;
    dirty = 1;
    Math::Vector4f down(0.0f, -1.0f, 0.0f);
    direction.v = down.v;
}

// FUNCTION: 0x005B9490
SoundEmitter::~SoundEmitter()
{
    instances.Clear(true);
    if (registered != 0)
    {
        SoundEmitter *self = this;
        SoundManager *mgr = SoundManager::Get();
        mgr->emitters.RemoveValue(self);
    }
}

// FUNCTION: 0x005B9520
void SoundEmitter::AttachInstance(SoundEventInstance *instance)
{
    if (instance != 0)
    {
        SoundEventInstance *inst = instance;
        if (instances.IndexOf(instance) == -1)
        {
            instances.push_back(instance);
        }
        inst->Set3DPosition(&position);
        inst->Set3DOrientation(&direction);
        inst->Set3DVelocity(&velocity);
        SoundManager *mgr = SoundManager::Get();
        if (mgr != 0 && registered == 0)
        {
            // the exe reuses the argument's slot for this emitter's address
            SoundEmitter *&self = reinterpret_cast<SoundEmitter *&>(instance);
            self = this;
            ECBase::ECDynArray<SoundEmitter *> *emitters = &SoundManager::Get()->emitters;
            if (emitters->IndexOf(self) == -1)
            {
                emitters->push_back(self);
            }
            registered = 1;
        }
    }
}

// FUNCTION: 0x005B95C0
void SoundEmitter::StopAllInstances()
{
    unsigned count = instances.size();
    for (unsigned i = 0; i < count; ++i)
    {
        SoundEventInstance *instance = *instances.GetOrDefault(i);
        if (instance)
        {
            instance->Stop(0);
        }
    }
    dirty = 0;
}

// FUNCTION: 0x0069F5E0
void SoundEmitter::SetPosition(const Math::Vector4f *pos)
{
    if (Vector3::NotEquals(reinterpret_cast<const Vector3 *>(&position), reinterpret_cast<const Vector3 *>(pos)))
    {
        position.v = pos->v;
        dirty = 1;
    }
}

// FUNCTION: 0x007CD400
void SoundEmitter::SetFromRotation(const Quaternion *quat)
{
    AxisVector3 up;
    Math::Float4 r;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Quaternion::RotateVector(reinterpret_cast<Vector3 *>(&r), quat, reinterpret_cast<const Vector3 *>(&up));
    if (Vector3::NotEquals(reinterpret_cast<const Vector3 *>(&direction), reinterpret_cast<const Vector3 *>(&r)))
    {
        direction.v = *reinterpret_cast<const __m128 *>(&r);
        dirty = 1;
    }
}
