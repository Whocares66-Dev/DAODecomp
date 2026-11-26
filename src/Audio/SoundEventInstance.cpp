#include "SoundEventInstance.h"
#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)
#include "EclipsePrivate/CContent.h"
#include "Quaternion.h"
#include "ECBase/ECString.h"
#include "SoundManager.h"

extern wchar_t DAT_00aebf7c[];


// From src/Audio/0x005B6560_SoundEventInstance_IsPlaying.cpp
// FUNCTION: 0x005B6560
bool SoundEventInstance::IsPlaying(bool arg)
{
    if (content != 0)
        return content->IsPlaying(arg);
    return false;
}

// From src/Audio/0x005B6580_SoundEventInstance_IsValid.cpp
// FUNCTION: 0x005B6580
bool SoundEventInstance::IsValid()
{
    if (content != 0)
        return content->IsValid();
    return false;
}

// From src/Audio/0x005B6600_SoundEventInstance_SetPlaybackPositionMs.cpp
// FUNCTION: 0x005B6600
unsigned char SoundEventInstance::SetPlaybackPositionMs(unsigned long long ms)
{
    if (content == 0)
        return 0;
    return content->SetPlaybackPositionMs(ms);
}

// From src/Audio/0x005B6670_SoundEventInstance_Pause.cpp
// FUNCTION: 0x005B6670
bool SoundEventInstance::Pause()
{
    if (content != 0) {
        notWanted = 1;
        return content->Pause();
    }
    return false;
}

// From src/Audio/0x005B6690_SoundEventInstance_Resume.cpp
// FUNCTION: 0x005B6690
bool SoundEventInstance::Resume()
{
    if (content != 0) {
        notWanted = 0;
        return content->Resume();
    }
    return false;
}

// From src/Audio/0x005B6700_SoundEventInstance_GetProperty.cpp
// FUNCTION: 0x005B6700
bool SoundEventInstance::GetProperty(ECBase::ECString* name, void* out)
{
    if (content != 0)
        return content->GetProperty(name, out);
    return false;
}

// From src/Audio/0x005B6740_SoundEventInstance_SetParameterByIndex.cpp
// FUNCTION: 0x005B6740
unsigned char SoundEventInstance::SetParameterByIndex(int index, const void* info)
{
    unsigned char r = 0;
    if (content != 0)
        r = content->SetParameterByIndex(index, info);
    return r;
}

// From src/Audio/0x005B6780_SoundEventInstance_Set3DVelocity.cpp
// FUNCTION: 0x005B6780
void SoundEventInstance::Set3DVelocity(const Math::Vector4f* velocity)
{
    if (content)
        content->Set3DVelocity((const float *)(velocity));
}

// From src/Audio/0x005B67A0_SoundEventInstance_GetPosition.cpp
// FUNCTION: 0x005B67A0
Vector3 SoundEventInstance::GetPosition()
{
    EclipsePrivate::CContent* c = content;
    if (c)
        return Vector3(c->position.x, c->position.y, c->position.z);
    return Vector3(0.0f, 0.0f, 0.0f);
}

// From src/Audio/0x005B67D0_SoundEventInstance_Set3DPosition.cpp
// FUNCTION: 0x005B67D0
void SoundEventInstance::Set3DPosition(const Math::Vector4f* position)
{
    if (content)
        content->Set3DPosition((const float *)(position));
}

// From src/Audio/0x005B6810_SoundEventInstance_SetOrientationFromQuat.cpp
// FUNCTION: 0x005B6810
void SoundEventInstance::SetOrientationFromQuat(const float* quat_xyzw)
{
    if (content)
    {
        __declspec(align(16)) float out[4];
        __declspec(align(16)) float v[4];
        v[0] = 0.0f;
        v[1] = 1.0f;
        v[2] = 0.0f;
        Quaternion::RotateVector(reinterpret_cast<Vector3*>(out),
            reinterpret_cast<const Quaternion*>(quat_xyzw),
            reinterpret_cast<const Vector3*>(v));
        content->Set3DOrientation(out);
    }
}

// From src/Audio/0x005B6860_SoundEventInstance_GetEventPath.cpp
// FUNCTION: 0x005B6860
bool SoundEventInstance::GetEventPath(ECBase::ECString* outName)
{
    if (content != 0) {
        *outName = content->eventPath;
        ECBase::ECString soundDef;
        int idx = -1;
        content->GetSoundDefIndex(&idx, soundDef);
        if (idx >= 0) {
            idx = (int)outName->find_last_of(L"/", 0xffffffff);
            if (idx > 0) {
                *outName = outName->Left(idx + 1) + soundDef;
            }
        }
        return true;
    }
    return false;
}

// From src/Audio/0x005B69A0_SoundEventInstance_SetReverbPresetName.cpp
// FUNCTION: 0x005B69A0
void SoundEventInstance::SetReverbPresetName(const ECBase::ECString& name)
{
    reverbPreset = name;
    if (content != 0)
        content->SetReverbPresetName(name);
}

// From src/Audio/0x005B69D0_SoundEventInstance_ApplyReverbInstance.cpp
// FUNCTION: 0x005B69D0
bool SoundEventInstance::ApplyReverbInstance()
{
    if (content != 0)
        return content->ApplyReverbInstance();
    return false;
}

// From src/Audio/0x005B6B30_SoundEventInstance_GetCategoryName.cpp
// FUNCTION: 0x005B6B30
bool SoundEventInstance::GetCategoryName(ECBase::ECString& outName)
{
    if (content != 0) {
        content->GetCategoryName(outName);
        return true;
    }
    return false;
}

// From src/Audio/0x005BAF30_SoundEventInstance_PinProject.cpp
// FUNCTION: 0x005BAF30
void SoundEventInstance::PinProject(bool pin)
{
    if (ownedByManager == 0 && holdsProject == 0 && pin) {
        ECBase::ECString path;
        if (GetEventPath(&path)) {
            int n = (int)path.find_first_of(DAT_00aebf7c, 0);
            if (n >= 0)
                {
                typedef ECBase::ECString& (ECBase::ECString::*CopyAssignment)(const ECBase::ECString&);
                const CopyAssignment copy = &ECBase::ECString::operator=;
                (projectName.*copy)(path.Left(n));
            }
            holdsProject = SoundManager::Get()->LoadProject(&projectName, false);
        }
    }
    ownedByManager = 1;
}
