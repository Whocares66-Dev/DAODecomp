#define DAO_GFF4_GETSTRINGBYID_NOALIAS
#include "SoundEventInstance.h"
#include "CCSoundObject.h"
#include "CCSoundObjectPannable.h"
#include "CCTriggerAudioVolume.h"
#include "ResRef.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <math.h>
#include <stdlib.h>
#include "SoundManager.h"
#include "CCArea.h"
#include "Gff4/BlockRef.h"
#include <string>
#include <vector>
#include "CCObject.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "dao_vc8_intrin.h"
#include "Gff4/TypeWord.h"
#include "EffectMatcherVector.h"
#include <string.h>
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "ECBase/ECString.h"
#include "CResGFF.h"
#include "CCModule.h"

extern const unsigned char DAT_00B59404;
static ECBase::ECString s_globalAmbiencePrefix(L"global_amb_");

__forceinline float DecibelToLinear(float v)
{
    return (float)pow(10.0, (double)(float)(v / 20.0));
}

void RemoveFromArea();

__forceinline void AddFieldInline(Gff4::Template &local, unsigned int id, unsigned int value)
{
    Gff4::FieldType typeWord(value);
    local.AddField(id, typeWord);
}

// FUNCTION: 0x007C1F10
CCSoundObject::CCSoundObject(int objectId) : CCObject(DAT_00B59404, objectId)
{
    maxDistanceMult = 0.0f;
    eventInstance = 0;
    active = 1;
    playingAsked = 0;
    occludable = 1;
    field_0x4a4 = 0;
    inWorld = 0;
    SetVisible(true);
}

// FUNCTION: 0x007C1FF0
void CCSoundObject::Stop()
{
    if (eventInstance != 0)
    {
        playingAsked = 0;
        eventInstance->Stop(0);
    }
}

// FUNCTION: 0x007C2010
void CCSoundObject::OnPositionChanged(void *position, int flag)
{
    CCObject::OnPositionChanged(position, flag);
    if (eventInstance != 0)
    {
        eventInstance->Set3DPosition(&this->position);
    }
}

// From src/Audio/0x007C2040_CCSoundObject_OnOrientationChanged.cpp
// FUNCTION: 0x007C2040
void CCSoundObject::OnOrientationChanged()
{
    CCObject::OnOrientationChanged();
    if (eventInstance != 0)
    {
        eventInstance->Set3DOrientation(&orientation);
    }
}

// From src/Audio/0x007C2060_CCSoundObject_SetAddToAreaFlag.cpp
// FUNCTION: 0x007C2060
void CCSoundObject::SetAddToAreaFlag(bool flag)
{
    field_0x4a4 = flag;
}

// From src/Audio/0x007C2090_CCSoundObject_SetActive.cpp
// FUNCTION: 0x007C2090
void CCSoundObject::SetActive(unsigned char inWorld)
{
    this->inWorld = inWorld;
    if (!inWorld)
    {
        Stop();
        SoundEventInstance *inst = eventInstance;
        if (inst != 0)
        {
            inst->~SoundEventInstance();
            ::operator delete(inst);
            eventInstance = 0;
        }
    }
    else
    {
        if (eventInstance == 0)
        {
            CreateEventInstance();
        }
    }
}

// FUNCTION: 0x007C20F0
void CCSoundObject::Play()
{
    if (eventInstance != 0)
    {
        playingAsked = 1;
        CCArea *area = GetArea();
        if (area != 0)
        {
            area->GetReverbPresetAtPoint(reinterpret_cast<float *>(&position), &reverbPreset);
            eventInstance->SetReverbPresetName(reverbPreset);
        }
        eventInstance->Start(0, false);
    }
}

// From src/Audio/0x007C2150_CCSoundObject_AIUpdate.cpp
// FUNCTION: 0x007C2150
void CCSoundObject::AIUpdate(float dt)
{
    if (active != 0 && playingAsked == 0 && inWorld != 0)
    {
        SoundManager *sm = SoundManager::Get();
        if (sm->gameMode != 9)
        {
            Play();
        }
    }
}

// From src/Audio/0x007C2190_CCSoundObject_SetActive.cpp
// FUNCTION: 0x007C2190
void CCSoundObject::SetActive(bool active)
{
    if (active != this->active)
    {
        this->active = active;
        if (active)
        {
            Play();
            return;
        }
        Stop();
    }
}

// From src/Audio/0x007C21C0_CCSoundObject_ReadFields.cpp
// FUNCTION: 0x007C21C0
int CCSoundObject::ReadFields(CResGFF *reader, unsigned int *structRef, unsigned int mode)
{
    CCObject::ReadFields(reader, structRef, mode);
    __declspec(align(16)) int unused = mode;
    int success;
    CResGFF *gff = (CResGFF *)reader;
    SetActive(gff->ReadFieldINT(structRef, "Active", &success, active) != 0);
    {
        sound = gff->ReadFieldCExoString(structRef, "Sound", &success, L"");
    }
    volume = gff->ReadFieldFLOAT(structRef, "Volume", &success, 0.0f);
    pitch = gff->ReadFieldFLOAT(structRef, "Pitch", &success, 0.0f);
    fadeInMs = gff->ReadFieldINT(structRef, "FadeIn", &success, 0);
    fadeOutMs = gff->ReadFieldINT(structRef, "FadeOut", &success, 0);
    maxDistanceMult = gff->ReadFieldFLOAT(structRef, "MaxDistanceMult", &success, 0.0f);
    coneInside = gff->ReadFieldFLOAT(structRef, "ConeInside", &success, 0.0f);
    coneOutside = gff->ReadFieldFLOAT(structRef, "ConeOutside", &success, 0.0f);
    coneVolume = gff->ReadFieldFLOAT(structRef, "ConeVolume", &success, 0.0f);
    priority = gff->ReadFieldINT(structRef, "Priority", &success, 0);
    occludable = gff->ReadFieldINT(structRef, "Occludable", &success, 0) != 0;
    return 1;
}

// FUNCTION: 0x007C23D0
int CCSoundObject::CreateEventInstance()
{
    if (!sound.empty())
    {
        eventInstance = new SoundEventInstance();
        bool flag = true;
        int n = (int)sound.find_first_of(L"/", 0);
        if (n > 0)
        {
            ECBase::ECString lower = sound.Left(n).ToLowerAscii();
            if (lower.find(s_globalAmbiencePrefix, 0) == 0)
                flag = false;
        }
        if (!eventInstance->Resolve(sound, true, flag, 0))
        {
            if (eventInstance)
            {
                delete eventInstance;
                eventInstance = 0;
            }
            return false;
        }
        eventInstance->occludable = occludable;
    }
    Math::Vector4f orient;
    Math::Vector4f pos;
    pos.x = position.x;
    pos.y = position.y;
    pos.z = position.z;
    orient.x = orientation.x;
    orient.y = orientation.y;
    orient.z = orientation.z;
    SetPosition(&pos, true);
    SetOrientation((const __m128 *)&orient);
    if (maxDistanceMult > 0.0f)
    {
        int props[20];
        float *f = (float *)props;
        int *v = props;
        if (eventInstance->GetEventProperties(props, true))
        {
            if (volume <= 0.0f)
            {
                float t = DecibelToLinear(volume);
                t = (volatile float &)t;
                if (t <= 0.001f)
                    t = 0.0f;
                f[1] *= t;
            }
            f[2] = pitch + f[2];
            v[17] = fadeInMs;
            v[18] = fadeOutMs;
            f[8] *= maxDistanceMult;
            f[7] *= maxDistanceMult;
            f[10] = coneInside;
            f[11] = coneOutside;
            if (coneVolume <= 0.0f)
            {
                float t = DecibelToLinear(coneVolume);
                t = (volatile float &)t;
                if (t <= 0.001f)
                    t = 0.0f;
                f[12] *= t;
            }
            eventInstance->SetEventProperties(props);
        }
    }
    return true;
}

// From src/Audio/0x007C2710_CCSoundObject_RemoveFromArea.cpp
// FUNCTION: 0x007C2710
void CCSoundObject::RemoveFromArea()
{
    CCArea *area = GetArea();
    if (area != 0)
    {
        unsigned int id = CGameObject_data.Get();
        area->RemoveObject(id);
    }
    areaId = -1;
}

// FUNCTION: 0x007C2750
int CCSoundObjectPannable::CreateEventInstance()
{
    int result = CCSoundObject::CreateEventInstance();
    if (eventInstance != 0)
    {
        int props[20];
        if (eventInstance->GetEventProperties(props, false))
        {
            ((float *)props)[12] = 1.0f;
            props[19] = 0;
            eventInstance->SetEventProperties(props);
        }
    }
    return result;
}

// From src/Audio/0x007C27A0_CCSoundObject_CCSoundObject.cpp
// FUNCTION: 0x007C27A0
CCSoundObject::~CCSoundObject()
{
    RemoveFromArea();
    if (eventInstance != 0)
    {
        eventInstance->Stop(0);
        SoundEventInstance *p = eventInstance;
        if (p != 0)
        {
            p->~SoundEventInstance();
            ::operator delete(p);
            eventInstance = 0;
        }
    }
}

// FUNCTION: 0x007C2880
int CCSoundObject::LoadFromAreaStruct(void *gff, void *gffStruct)
{
    ResRef res;
    int r = ReadFields((CResGFF *)gff, (unsigned int *)gffStruct, 2);
    int b = CGameObject_data.Get();
    g_clientExoApp->GetModule()->SetNamedSlot(&tagText, b);
    ECBase::ECString text;
    ECBase::ECString::Format(&text, L"(%u)%ls", CGameObject_data.Get(), tagText.c_str());
    return r;
}

// From src/Audio/0x007C2970_CCSoundObject_SaveToStruct.cpp
// FUNCTION: 0x007C2970
void CCSoundObject::SaveToStruct(void *saveStruct)
{
    Gff4::BlockRef *blk = (Gff4::BlockRef *)saveStruct;
    CCObject::SaveToStruct(saveStruct);
    blk->SetStringById(0x4204, &tagText);
    saveStruct = (void *)(unsigned int)active;
    blk->SetInt32(0x4205, &saveStruct);
    blk->SetStringById(0x4206, &sound);
    blk->SetFloat(0x4207, &position.x);
    blk->SetFloat(0x4208, &position.y);
    blk->SetFloat(0x4209, &position.z);
    blk->SetFloat(0x420a, &orientation.x);
    blk->SetFloat(0x420b, &orientation.y);
    blk->SetFloat(0x420c, &orientation.z);
    *(float *)&saveStruct = 1.0f;
    blk->SetFloat(0x420d, (float *)&saveStruct);
    blk->SetFloat(0x420e, &volume);
    blk->SetFloat(0x420f, &pitch);
    blk->SetInt32(0x4210, &fadeInMs);
    blk->SetInt32(0x4211, &fadeOutMs);
    blk->SetFloat(0x4212, &maxDistanceMult);
    blk->SetFloat(0x4213, &coneInside);
    blk->SetFloat(0x4214, &coneOutside);
    blk->SetFloat(0x4215, &coneVolume);
    blk->SetInt32(0x4216, &priority);
    saveStruct = (void *)(unsigned int)occludable;
    blk->SetInt32(0x4217, &saveStruct);
}

// FUNCTION: 0x007C2B20
CCSoundObjectPannable::CCSoundObjectPannable(CCTriggerAudioVolume *owner, int objectId) : CCSoundObject(objectId)
{
    ownerVolume = owner;
    unk4B4 = 1.0f;
    unk4B0 = 1.0f;
    Vector3f zero;
    _mm_store_ps((float *)&lastListenerPosition, _mm_load_ps((float *)&zero));
    positionUpdateTimer = 0.0f;
}

// FUNCTION: 0x007C2BE0
int CCSoundObject::LoadFromSaveStruct(void *saveStruct)
{
    Gff4::BlockRef *blk = static_cast<Gff4::BlockRef *>(saveStruct);
    int ok = CCObject::LoadFromStruct(blk);

    ok |= 1;
    saveStruct = 0;
    tagText = blk->GetStringById(0x4204, *reinterpret_cast<const ECBase::ECString *>(&saveStruct));
    saveStruct = 0;
    active = blk->GetRawDword(0x4205, reinterpret_cast<unsigned int *>(&saveStruct)) != 0;
    saveStruct = 0;
    sound = blk->GetStringById(0x4206, *reinterpret_cast<const ECBase::ECString *>(&saveStruct));
    saveStruct = 0;
    position.x = blk->GetFloat(0x4207, *reinterpret_cast<const float *>(&saveStruct));
    saveStruct = 0;
    position.y = blk->GetFloat(0x4208, *reinterpret_cast<const float *>(&saveStruct));
    saveStruct = 0;
    position.z = blk->GetFloat(0x4209, *reinterpret_cast<const float *>(&saveStruct));
    saveStruct = 0;
    orientation.x = blk->GetFloat(0x420a, *reinterpret_cast<const float *>(&saveStruct));
    saveStruct = 0;
    orientation.y = blk->GetFloat(0x420b, *reinterpret_cast<const float *>(&saveStruct));
    saveStruct = 0;
    orientation.z = blk->GetFloat(0x420c, *reinterpret_cast<const float *>(&saveStruct));
    saveStruct = 0;
    orientation.w = blk->GetFloat(0x420d, *reinterpret_cast<const float *>(&saveStruct));
    saveStruct = 0;
    volume = blk->GetFloat(0x420e, *reinterpret_cast<const float *>(&saveStruct));
    saveStruct = 0;
    pitch = blk->GetFloat(0x420f, *reinterpret_cast<const float *>(&saveStruct));
    saveStruct = 0;
    fadeInMs = blk->GetRawDword(0x4210, reinterpret_cast<unsigned int *>(&saveStruct));
    saveStruct = 0;
    fadeOutMs = blk->GetRawDword(0x4211, reinterpret_cast<unsigned int *>(&saveStruct));
    saveStruct = 0;
    maxDistanceMult = blk->GetFloat(0x4212, *reinterpret_cast<const float *>(&saveStruct));
    saveStruct = 0;
    coneInside = blk->GetFloat(0x4213, *reinterpret_cast<const float *>(&saveStruct));
    saveStruct = 0;
    coneOutside = blk->GetFloat(0x4214, *reinterpret_cast<const float *>(&saveStruct));
    saveStruct = 0;
    coneVolume = blk->GetFloat(0x4215, *reinterpret_cast<const float *>(&saveStruct));
    saveStruct = 0;
    priority = blk->GetRawDword(0x4216, reinterpret_cast<unsigned int *>(&saveStruct));
    saveStruct = 0;
    occludable = blk->GetRawDword(0x4217, reinterpret_cast<unsigned int *>(&saveStruct)) != 0;
    int g = CGameObject_data.Get();
    g_clientExoApp->GetModule()->SetNamedSlot(&tagText, g);
    return ok;
}

// FUNCTION: 0x007C2EE0
void CCSoundObjectPannable::AIUpdate(float seconds)
{
    static const float s_placedRearmSeconds = 0.06f;
    static const double s_randomRearmStepSeconds = 0.00029999998514540493;
    static const double s_randomRearmOffsetSeconds = 0.004999999888241291;

    if (eventInstance == 0 || ownerVolume == 0)
        return;
    positionUpdateTimer = seconds + positionUpdateTimer;
    CCSoundObject::AIUpdate(seconds);
    if (SoundManager::Get()->gameMode == 9)
        return;
    Math::Vector4f d;
    Math::Vector4f listener;
    SoundManager::Get()->GetListenerPosition(&listener);
    CCTriggerAudioVolume *owner = ownerVolume;
    _mm_store_ps((float *)&d, _mm_sub_ps(_mm_load_ps((float *)&owner->position), _mm_load_ps((float *)&listener)));
    float dist = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    if (!(dist - eventInstance->maxDistance > owner->boundingRadius))
    {
        CCArea *area = GetArea();
        if (area != 0)
        {
            if (area->soundsRegionsAtListener.VectorContains(ownerVolume->CGameObject_data.Get()))
            {
                eventInstance->Set3DPosition(&listener);
                return;
            }
            __m128 previous = _mm_load_ps(&lastListenerPosition.x);
            __m128 current = _mm_load_ps(&listener.x);
            _ReadBarrier();
            _mm_store_ps(&d.x, _mm_sub_ps(current, previous));
            dist = Vector3::Magnitude(*(Vector3 *)&d);
            float four = 4.0f;
            if (positionUpdateTimer >= (double)s_placedRearmSeconds || dist > four)
            {
                int r = rand() % 100;
                positionUpdateTimer = (float)(r * s_randomRearmStepSeconds - s_randomRearmOffsetSeconds);
                float quarter = 0.25f;
                if (dist > quarter)
                {
                    d.x = 0.0f;
                    d.y = 0.0f;
                    d.z = 0.0f;
                    _mm_store_ps((float *)&lastListenerPosition, *(__m128 *)&listener);
                    ownerVolume->GetNearestPointOnOutline(&listener, &d);
                    d.z = listener.z;
                    eventInstance->Set3DPosition(&d);
                    Math::Vector4f n;
                    Math::Vector4f diff;
                    _mm_store_ps((float *)&diff, _mm_sub_ps(*(__m128 *)&listener, _mm_load_ps((float *)&d)));
                    eventInstance->Set3DOrientation(
                        (const Math::Vector4f *)Vector3::Normalized((Vector3 *)&n, (Vector3 *)&diff));
                    positionUpdateTimer = s_placedRearmSeconds;
                }
            }
        }
    }
}

// FUNCTION: 0x007C3110
void CCSoundObject::AddToArea(void *area)
{
    CCObject::SetLocation((CCArea *)area, &position, 0);
    unsigned int id = CGameObject_data.Get();
    ECBase::ECDynArray<unsigned int> &list = ((CCArea *)area)->soundObjectIds;
    if (list.IndexOf(id) == -1)
    {
        list.push_back(id);
    }
    if (field_0x4a4 != 0)
    {
        SetAddToAreaFlag(true);
    }
}

// From src/Audio/0x007C3170_CCSoundObject_SaveTemplate.cpp
// FUNCTION: 0x007C3170
unsigned int CCSoundObject::SaveTemplate(void *schema)
{
    Gff4::Template local(0x31444e53);
    CCObject::SaveSchema_IdTagPosition(&local, (int)schema);
    AddFieldInline(local, 0x4204, 0xe);
    AddFieldInline(local, 0x4205, 5);
    AddFieldInline(local, 0x4206, 0xe);
    AddFieldInline(local, 0x4207, 8);
    AddFieldInline(local, 0x4208, 8);
    AddFieldInline(local, 0x4209, 8);
    AddFieldInline(local, 0x420a, 8);
    AddFieldInline(local, 0x420b, 8);
    AddFieldInline(local, 0x420c, 8);
    AddFieldInline(local, 0x420d, 8);
    AddFieldInline(local, 0x420e, 8);
    AddFieldInline(local, 0x420f, 8);
    AddFieldInline(local, 0x4210, 5);
    AddFieldInline(local, 0x4211, 5);
    AddFieldInline(local, 0x4212, 8);
    AddFieldInline(local, 0x4213, 8);
    AddFieldInline(local, 0x4214, 8);
    AddFieldInline(local, 0x4215, 8);
    AddFieldInline(local, 0x4216, 5);
    AddFieldInline(local, 0x4217, 5);
    return ((Gff4::RootedFile *)schema)->AddTemplate(&local);
}

// the exe folds this trivial body with Stub::ReturnThis (0x0079AF30)
CCSoundObjectPannable *CCSoundObjectPannable::AsSoundObjectPannable()
{
    return this;
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void CCSoundObject::RestoreState()
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void CCSoundObject::Update()
{
}
