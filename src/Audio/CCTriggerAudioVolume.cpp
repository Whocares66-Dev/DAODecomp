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

extern unsigned int DAT_00c34aa0;

// An element of the sound list, or the static default past the end.
static __forceinline unsigned int &SoundAt(FixedArray<unsigned int> &list, unsigned int i)
{
    if (i >= list.Size())
        return DAT_00c34aa0;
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

// FUNCTION: 0x00799B90
void CCTriggerAudioVolume::WriteSoundListToSave(void *blockRef)
{
    Gff4::BlockRef list;
    int elem[3];
    unsigned int index;

    ((Gff4::BlockRef *)blockRef)->GetStructListField(&list, 0x3eef);
    if (list.block != 0)
    {
        list.ResizeList(sounds.Size());
        index = 0;
        if (sounds.Size() > 0)
        {
            do
            {
                list.GetStructListElement(elem, index);
                unsigned int *p;
                if (index >= sounds.Size())
                {
                    p = &DAT_00c34aa0;
                }
                else
                {
                    p = sounds.Data() + index;
                }
                CCSoundObject *obj = g_clientExoApp->GetSoundObjectById(*p);
                if (obj != 0)
                {
                    obj->SaveToStruct(elem);
                }
                index = index + 1;
            } while (index < sounds.Size());
        }
    }
}

// FUNCTION: 0x0079A000
int CCTriggerAudioVolume::ReadSoundList(CResGFF *gff, unsigned int *gffStruct)
{
    unsigned int count;
    unsigned int i;
    unsigned int elem;
    int success;
    char list[0x14];
    if (gff->GetList(list, gffStruct, "SoundList") != 0)
    {
        count = gff->GetListCount(list);
        sounds.Resize(count);
        i = 0;
        if (i < count)
        {
            do
            {
                if (gff->GetListElement(&elem, list, i) != 0 && gff->GetStructType(&elem) == 6)
                {
                    unsigned int id = gff->ReadFieldDWORD(&elem, "ObjectId", &success, 0xffffffff);
                    CCSoundObject *so;
                    so = new CCSoundObjectPannable(this, id);
                    if (so != 0)
                    {
                        if (so->LoadFromAreaStruct(gff, &elem))
                        {
                            so->SetPosition(&position, false);
                            unsigned int v = so->CGameObject_data.Get();
                            SoundAt(sounds, i) = v;
                        }
                        else
                        {
                            delete so;
                        }
                    }
                }
                i = i + 1;
            } while (i < count);
        }
    }
    return 1;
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
            unk530 = 0.0f;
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
                    double cur = unk530;
                    float len = LengthXYZ(diff);
                    float res = (cur > (double)len) ? unk530 : LengthXYZ(copy.v);
                    i = i + 1;
                    p = p + 1;
                    unk530 = res;
                    _WriteBarrier();
                } while (i < pointCount);
            }
        }
    }
    unk530 = unk534 + unk530;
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
                            dest = &DAT_00c34aa0;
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
CCTriggerAudioVolume::CCTriggerAudioVolume() : unk530(0.0f), sounds(0)
{
    unk534 = 4.0f;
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
