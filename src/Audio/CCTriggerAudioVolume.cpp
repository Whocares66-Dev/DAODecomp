#include "Gff4/BlockRef.h"
#include "CCTriggerAudioVolume.h"
#include "CCSoundObject.h"
#include "CCSoundObjectPannable.h"
#include "CClientExoApp.h"
#include "CResGFF.h"
#include "Math/Vector4f.h"
#include "Gff4/Template.h"
#include "Gff4/RootedFile.h"
#include <xmmintrin.h>
#include <math.h>
#include <intrin.h>
#pragma intrinsic(_WriteBarrier)

// An element of the sound list, or the static default past the end.
static __forceinline unsigned int &SoundAt(FixedArray<unsigned int> &list, unsigned int i)
{
    if (i >= list.Size())
        return FixedArray<unsigned int>::s_default;
    return list.Data()[i];
}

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

// FUNCTION: 0x0079B550
CCTriggerAudioVolume::CCTriggerAudioVolume() : boundingRadius(0.0f), sounds(0)
{
    unk534 = 4.0f;
}

// FUNCTION: 0x00A11120
int CCTriggerAudioVolume::GetTriggerKind()
{
    return 4;
}

// FUNCTION: 0x0079B5F0
int CCTriggerAudioVolume::GetDataClass()
{
    return s_dataClass;
}

// FUNCTION: 0x0079BA00
void __cdecl CCTriggerAudioVolume::DefineSaveStruct(void *templ, void *registry)
{
    CCTriggerAudioReverb::DefineSaveStruct(templ, registry);
    ((Gff4::Template *)templ)->AddField(0x3eef, Gff4::FieldType(CCSoundObject::SaveTemplate(registry) | 0xc0000000));
}

// FUNCTION: 0x0079BD10
void __cdecl CCTriggerAudioVolume::RegisterSaveStruct(void *registry)
{
    Gff4::Template buf(0x56415254);
    CCTriggerAudioVolume::DefineSaveStruct(&buf, registry);
    CCTriggerAudioVolume::s_dataClass = ((Gff4::RootedFile *)registry)->AddTemplate(&buf);
}

int CCTriggerAudioVolume::s_dataClass;
