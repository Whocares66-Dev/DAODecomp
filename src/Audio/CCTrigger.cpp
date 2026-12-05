// The original translation unit of the object 0x0079A450..0x0079ACF0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AudioPCH.h"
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
#include "SoundManager.h"
#include "ECStack.h"
#include "Gff4/Block.h"
#include "Gff4/Field.h"
#include "Gff4/File.h"
#include "Gff4/TemplateView.h"
#include "Gff4/TypeWord.h"
#include <list>

template __declspec(noinline) std::pair<std::list<unsigned int>::iterator, bool>::pair();

static __forceinline void ReverbFromTrigger(CCTriggerAudioReverb *t)
{
    ECBase::ECString s;
    s = t->reverbString;
    SoundManager::Get()->SetReverbPreset(s, 0.0f, -1.0f);
}

// FUNCTION: 0x0079A450
void CCTriggerAudioReverb::SaveToStruct(void *blockRef)
{
    CCTrigger::SaveToStruct(blockRef);
    ((Gff4::BlockRef *)blockRef)->SetStringById(0x3eec, &this->reverbString);
}

// FUNCTION: 0x0079A480
int CCTriggerAudioMusicVolume::Load(void *gff, void *gffStruct, int mode)
{
    return CCTrigger::Load(gff, gffStruct, mode);
}

// FUNCTION: 0x0079A490
int CCTriggerAudioVolume::Load(void *gff, void *gffStruct, int mode)
{
    int r = CCTrigger::Load(gff, gffStruct, mode);
    if (r == 1)
    {
        Vector3f *p = points;
        if (p != 0)
        {
            boundingRadius = 0.0f;
            int i = 0;
            if (pointCount > 0)
            {
                do
                {
                    __m128 a = position.v;
                    Math::Vector4f diff;
                    diff.v = _mm_sub_ps(a, *(__m128 *)p);
                    Math::Vector4f copy;
                    _mm_store_ps(&copy.x, diff.v);
                    double cur = boundingRadius;
                    float len = LengthXYZ(diff);
                    float res = (cur > (double)len) ? boundingRadius : LengthXYZ(copy.v);
                    i = i + 1;
                    p = p + 1;
                    boundingRadius = res;
                    _WriteBarrier();
                } while (i < pointCount);
            }
        }
    }
    boundingRadius = unk534 + boundingRadius;
    return r;
}

// FUNCTION: 0x0079A5D0
int CCTriggerAudioVolume::ReadFields(CResGFF *gff, unsigned int *gffStruct, unsigned int mode)
{
    int r = CCTriggerAudioReverb::ReadFields(gff, gffStruct, mode);
    ReadSoundList(gff, gffStruct);
    return r;
}

// FUNCTION: 0x0079A600
void CCTriggerAudioVolume::SaveToStruct(void *blockRef)
{
    CCTriggerAudioReverb::SaveToStruct(blockRef);
    WriteSoundListToSave(blockRef);
}

// FUNCTION: 0x0079A620
int CCTriggerAudioVolume::LoadSoundListFromSave(void *blockRef)
{
    Gff4::BlockRef list;
    int elem[3];

    if (*(int *)blockRef != 0)
    {
        ((Gff4::BlockRef *)blockRef)->GetStructListField(&list, 0x3eef);
        unsigned int count = list.GetListCount();
        FixedArray<unsigned int> *soundList = &sounds;
        soundList->Resize(count);
        unsigned int index = 0;
        if (index < count)
        {
            blockRef = (void *)0xffffffff;
            do
            {
                list.GetStructListElement(elem, index);
                int objId = ((Gff4::BlockRef *)elem)->GetRawDword(0x17, (unsigned int *)&blockRef);
                CCSoundObject *obj = new CCSoundObjectPannable(this, objId);
                if (obj != 0)
                {
                    if (obj->LoadFromSaveStruct(elem) != 0)
                    {
                        ((CCObject *)obj)->SetPosition(&position, false);
                        unsigned int id = obj->CGameObject_data.Get();
                        unsigned int *dest;
                        if (index >= soundList->Size())
                            dest = &FixedArray<unsigned int>::s_default;
                        else
                            dest = soundList->Data() + index;
                        *dest = id;
                    }
                    else
                    {
                        delete obj;
                    }
                }
                index = index + 1;
            } while (index < count);
        }
        return 1;
    }
    return 0;
}

// From src/Resources/0x0079A770_Gff4_BlockRef_GetListElementVector3.cpp
// FUNCTION: 0x0079A770
void *Gff4::BlockRef::GetListElementVector3(float *out, unsigned int index)
{
    Gff4::Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        unsigned int size = block->file->GetTypeSizeFwd(TypeWord(offset));
        child->ReadVector3Checked(out, size * index + 4, TypeWord(offset));
        return out;
    }
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
    return out;
}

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

// FUNCTION: 0x0079AB70
void CCTriggerAudioReverb::OnExit(bool controlled)
{
    if (controlled)
    {
        CCArea *area = GetArea();
        if (area != 0)
        {
            unsigned int v = CGameObject_data.Get();
            area->reverbStack.ListRemoveValue(&v);
            ECBase::ECList<unsigned int>::Cursor it;
            static_cast<ECStack<unsigned int> *>(static_cast<ECBase::ECList<unsigned int> *>(&area->reverbStack))
                ->Top(&it);
            if (it.second)
            {
                unsigned int *p = area->reverbStack.DerefValidListIterator(&it);
                unsigned int id = *p;
                CCTriggerAudioReverb *t = static_cast<CCTriggerAudioReverb *>(g_clientExoApp->GetTriggerById(id));
                if (t != 0)
                {
                    ReverbFromTrigger(t);
                }
            }
            else
            {
                area->ApplyReverbPreset(-1.0f);
            }
        }
        else
        {
            SoundManager::Get()->SetReverbPreset(L"", 0.0f, -1.0f);
        }
    }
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
