// The original translation unit of the object 0x0079A7E0..0x0079AB70 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CCTriggerAreaTransition.h"
#include "CCTriggerAudioMusicVolume.h"
#include "CCTriggerAudioVolume.h"
#include "CCTriggerTrap.h"
#include "Math/Vector4f.h"
#include "Math/Vector3f.h"
#include "CCTrigger.h"
#include "Gff4/RootedFile.h"
#include "Gff4/BlockRef.h"
#include <math.h>
#include <xmmintrin.h>
#include <string>
#include <vector>
#include "CCObject.h"
#include "CCArea.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "CCModule.h"
#include "CScriptEvent.h"
#include "ObjectTimer.h"
#include "Clock.h"
#include "ResRef.h"
#include "CResRef.h"
#include "CResGFF.h"
#include "CExoGFF.h"
#include "Gff4/Template.h"
#pragma hdrstop

__forceinline float Abs(float v)
{
    return (float)fabs(v);
}

namespace SaveSchema
{
void __cdecl AddObjectEventScriptField(void *builder, void *arg);

void __cdecl AddCommandListAndActionQueueFields(Gff4::Template *builder, void *arg);

} // namespace SaveSchema

extern const unsigned char DAT_00B593FE;

// The default arguments are distinct temporaries with their own lifetimes (Load
// 0x0079A1D0).

// By-value construction preserves the temporary and its cleanup at the
// assignment.

#include <windows.h>
#include "SmartData/Attribute.h"
#include "CGameObject.h"

#include "CCSoundObject.h"
#include "CCSoundObjectPannable.h"
#include <intrin.h>
#pragma intrinsic(_WriteBarrier)

// An element of the sound list, or the static default past the end.

static __forceinline float LengthXYZ(const Math::Vector4f &v)
{
    return (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

static __forceinline float LengthXYZ(__m128 v)
{
    Math::Vector4f t;
    t.v = v;
    return (float)sqrt(t.x * t.x + t.y * t.y + t.z * t.z);
}

#include "CCTriggerAudioReverb.h"
#include "ECBase/ECString.h"

// FUNCTION: 0x0079A7E0
int CCTrigger::LoadFromStruct(void *saveStruct)
{
    if (*(int *)saveStruct != 0)
    {
        this->spawnHandled = 1;
        CCObject::LoadFromStruct(saveStruct);
        Gff4::BlockRef local;
        ((Gff4::BlockRef *)saveStruct)->GetStructFieldRef(&local, 0x3ee5);
        if (local.block != 0)
        {
            Math::Vector4f tmp;
            tmp.x = this->position.x;
            tmp.y = this->position.y;
            tmp.z = this->position.z;
            this->pointCount = local.GetListCount();
            this->outlineCount = this->pointCount;
            if (this->points != 0)
            {
                ::operator delete(this->points);
                this->points = 0;
            }
            if (this->outlineIndices != 0)
            {
                ::operator delete(this->outlineIndices);
                this->outlineIndices = 0;
            }
            this->points = new Vector3f[this->pointCount];
            this->outlineIndices = new unsigned int[this->pointCount];
            for (int i = 0; i < this->pointCount; ++i)
            {
                Math::Vector4f out;
                local.GetListElementVector3(&out.x, i);
                *(__m128 *)&(*(Vector3f *volatile *)&this->points)[i] = _mm_add_ps(out.v, tmp.v);
                this->outlineIndices[i] = i;
            }
        }
        return 1;
    }
    this->spawnHandled = 0;
    return 0;
}

// From src/World/0x0079A9B0_CCTrigger_LoadFromStruct.cpp
// FUNCTION: 0x0079A9B0
int CCTriggerTrap::LoadFromStruct(void *saveStruct)
{
    if (*(int *)saveStruct != 0)
    {
        CCTrigger::LoadFromStruct(saveStruct);
        return 1;
    }
    return 0;
}

// From src/Audio/0x0079A9D0_CCTriggerAudioReverb_LoadFromStruct.cpp
// FUNCTION: 0x0079A9D0
int CCTriggerAudioReverb::LoadFromStruct(void *blockRef)
{
    if (*(int *)blockRef != 0)
    {
        CCTrigger::LoadFromStruct(blockRef);
        this->reverbString = ((Gff4::BlockRef *)blockRef)->GetStringById(0x3eec, L"");
        return 1;
    }
    return 0;
}

// From src/Audio/0x0079AAA0_CCTriggerAudioMusicVolume_LoadFromStruct.cpp
// FUNCTION: 0x0079AAA0
int CCTriggerAudioMusicVolume::LoadFromStruct(void *blockRef)
{
    Gff4::BlockRef *br = (Gff4::BlockRef *)blockRef;
    if (*(int *)blockRef != 0)
    {
        CCTrigger::LoadFromStruct(blockRef);
        blockRef = 0;
        enterState = br->GetRawDword(0x3ef1, (unsigned *)&blockRef);
        blockRef = 0;
        exitState = br->GetRawDword(0x3ef2, (unsigned *)&blockRef);
        enterStateDelaySeconds = br->GetFloat(0x3ef3, 0.0f);
        exitStateDelaySeconds = br->GetFloat(0x3ef4, 0.0f);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x0079AB40
int CCTriggerAudioVolume::LoadFromStruct(void *saveStruct)
{
    if (*(void **)saveStruct != 0)
    {
        CCTriggerAudioReverb::LoadFromStruct(saveStruct);
        LoadSoundListFromSave(saveStruct);
        return 1;
    }
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
CCTriggerAreaTransition *CCTrigger::AsTriggerAreaTransition()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
CCTriggerAudioMusicVolume *CCTrigger::AsTriggerAudioMusicVolume()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
CCTriggerAudioReverb *CCTrigger::AsTriggerAudioReverb()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
CCTriggerAudioVolume *CCTrigger::AsTriggerAudioVolume()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
CCTriggerTrap *CCTrigger::AsTriggerTrap()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
int CCTrigger::GetTriggerKind()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CCTrigger::OnEnter(bool)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CCTrigger::OnExit(bool)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void CCTrigger::RestoreState()
{
}
