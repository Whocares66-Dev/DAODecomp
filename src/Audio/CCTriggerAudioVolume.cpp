// The original translation unit of the object 0x0079A490..0x0079A7E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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
#pragma hdrstop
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

#include "TintBlock.h"
#include "Gff4/Block.h"
#include "Gff4/Field.h"
#include "Gff4/File.h"
#include "Gff4/TemplateView.h"
#include "Gff4/TypeWord.h"
#include "ECBase/ECString.h"
#include "LocString.h"
#include "Quaternion.h"
#include <string.h>

static __forceinline unsigned int GetFieldOffset(const Gff4::Field *field)
{
    return field->offset;
}

static __forceinline unsigned int GetFieldOffset(const volatile Gff4::Field *field)
{
    return field->offset;
}

static __forceinline Gff4::Field *Find(Gff4::BlockRef *ref, Gff4::TemplateView *out, unsigned int id)
{
    Gff4::File *file = ref->block->file;
    return file->GetTemplateViewRef(out, ref->offset)->FindFieldById(id);
}

static __forceinline unsigned int AddOffset(unsigned int a, unsigned int b)
{
    return a + b;
}

static __forceinline Gff4::File *PrepareListLayout(Gff4::Block *block, unsigned int &size, unsigned int &padding,
                                                   unsigned int &alignment)
{
    Gff4::File *file = block->file;
    alignment = padding = size = 0;
    return file;
}

static __forceinline void SetStructListRef(Gff4::BlockRef *result, Gff4::Block *block, unsigned int offset,
                                           unsigned int type)
{
    result->blockOffset = offset;
    result->block = block;
    result->offset = type;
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

int CCTriggerAudioVolume::s_dataClass;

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

// FUNCTION: 0x0079B550
CCTriggerAudioVolume::CCTriggerAudioVolume() : boundingRadius(0.0f), sounds(0)
{
    unk534 = 4.0f;
}

// FUNCTION: 0x0079B5F0
int CCTriggerAudioVolume::GetDataClass()
{
    return s_dataClass;
}
