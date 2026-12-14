#include "PCH/GamePCH.h"
#include "ResRef.h"
#include "SoundEventInstance.h"
#include "CCSoundObjectPannable.h"
#include "CCTriggerAudioVolume.h"
#include "SoundManager.h"
#include "CCArea.h"
#include "Gff4/ZeroWordDefault.h"
#include "Gff4/BlockRef.h"
#include "Gff4/FieldIds.h"
#include "CClientExoApp.h"
#include "Gff4/RootedFile.h"
#include "Gff4/FieldTypeCode.h"
#include "CCModule.h"

extern const unsigned char DAT_00B59404;
// FUNCTION: 0x00AD2F00 `dynamic initializer for 's_globalAmbiencePrefix''
// FUNCTION: 0x00AD8700 `dynamic atexit destructor for 's_globalAmbiencePrefix''
static ECBase::ECString s_globalAmbiencePrefix(L"global_amb_");

inline float DecibelToLinear(float v)
{
    return pow(10.0f, v / 20.0f);
}

static inline void ApplyGain(float &level, float gain)
{
    if (gain <= 0.001f)
        gain = 0.0f;
    level *= gain;
}

// FUNCTION: 0x007C1F10
CCSoundObject::CCSoundObject(int objectId) : CCObject(DAT_00B59404, objectId)
{
    maxDistanceMult = 0.0f;
    eventInstance = 0;
    active = true;
    playingAsked = false;
    occludable = true;
    addToArea = false;
    inWorld = 0;
    SetVisible(true);
}

// FUNCTION: 0x007C1FF0
void CCSoundObject::Stop()
{
    if (eventInstance != 0)
    {
        playingAsked = false;
        eventInstance->Stop(false);
    }
}

// FUNCTION: 0x007C2010
void CCSoundObject::OnPositionChanged(const Math::Vector4f *position, int flag)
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
    addToArea = flag;
}

// From src/Audio/0x007C2090_CCSoundObject_SetActive.cpp
// Overrides CCObject::SetActive(unsigned char) at vtable slot 80 (cannot be
// renamed without breaking slot 80); semantically SetInWorld — writes `inWorld`
// (+0x4A2) and creates/destroys `eventInstance`, leaving `active` (+0x4A0) alone.
// FUNCTION: 0x007C2090
void CCSoundObject::SetActive(unsigned char inWorld)
{
    this->inWorld = inWorld;
    if (!inWorld)
    {
        Stop();
        if (eventInstance != 0)
        {
            delete eventInstance;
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
        playingAsked = true;
        CCArea *area = GetArea();
        if (area != 0)
        {
            area->GetReverbPresetAtPoint(&position.x, &reverbPreset);
            eventInstance->SetReverbPresetName(reverbPreset);
        }
        eventInstance->Start(false, false);
    }
}

// From src/Audio/0x007C2150_CCSoundObject_AIUpdate.cpp
// FUNCTION: 0x007C2150
void CCSoundObject::AIUpdate(float dt)
{
    if (active && !playingAsked && inWorld != 0)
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
    // The original aligns this stack frame to 16 bytes before installing the exception handler.
    __declspec(align(16)) unsigned int flags = mode;
    CCObject::ReadFields(reader, structRef, flags);
    int success;
    SetActive(reader->ReadFieldINT(structRef, "Active", &success, active) != 0);
    sound = reader->ReadFieldCExoString(structRef, "Sound", &success, L"");
    volume = reader->ReadFieldFLOAT(structRef, "Volume", &success, 0.0f);
    pitch = reader->ReadFieldFLOAT(structRef, "Pitch", &success, 0.0f);
    fadeInMs = reader->ReadFieldINT(structRef, "FadeIn", &success, 0);
    fadeOutMs = reader->ReadFieldINT(structRef, "FadeOut", &success, 0);
    maxDistanceMult = reader->ReadFieldFLOAT(structRef, "MaxDistanceMult", &success, 0.0f);
    coneInside = reader->ReadFieldFLOAT(structRef, "ConeInside", &success, 0.0f);
    coneOutside = reader->ReadFieldFLOAT(structRef, "ConeOutside", &success, 0.0f);
    coneVolume = reader->ReadFieldFLOAT(structRef, "ConeVolume", &success, 0.0f);
    priority = reader->ReadFieldINT(structRef, "Priority", &success, 0);
    occludable = reader->ReadFieldINT(structRef, "Occludable", &success, 0) != 0;
    return 1;
}

// FUNCTION: 0x007C23D0
int CCSoundObject::CreateEventInstance()
{
    if (!sound.empty())
    {
        eventInstance = new SoundEventInstance();
        bool precache = true;
        int slash = sound.find_first_of(L"/");
        if (slash > 0)
        {
            ECBase::ECString projectName = sound.Left(slash).ToLowerAscii();
            if (projectName.find(s_globalAmbiencePrefix, 0) == 0)
                precache = false;
        }
        if (!eventInstance->Resolve(sound, true, precache, false))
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
    Math::Vector4f pos(position.x, position.y, position.z);
    Math::Vector4f orient(orientation.x, orientation.y, orientation.z);
    SetPosition(&pos, true);
    SetOrientation(&orient);
    if (maxDistanceMult > 0.0f)
    {
        EventProperties props;
        if (eventInstance->GetEventProperties(&props, true))
        {
            if (volume <= 0.0f)
            {
                ApplyGain(props.volume, DecibelToLinear(volume));
            }
            props.pitch = pitch + props.pitch;
            props.fadeInMs = fadeInMs;
            props.fadeOutMs = fadeOutMs;
            props.maxDistance *= maxDistanceMult;
            props.minDistance *= maxDistanceMult;
            props.coneInsideAngle = coneInside;
            props.coneOutsideAngle = coneOutside;
            if (coneVolume <= 0.0f)
            {
                ApplyGain(props.coneOutsideVolume, DecibelToLinear(coneVolume));
            }
            eventInstance->SetEventProperties(&props);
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
        EventProperties props;
        if (eventInstance->GetEventProperties(&props, false))
        {
            props.coneOutsideVolume = 1.0f;
            props.positionRandomization = 0;
            eventInstance->SetEventProperties(&props);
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
        eventInstance->Stop(false);
        if (eventInstance)
        {
            delete eventInstance;
            eventInstance = 0;
        }
    }
}

// FUNCTION: 0x007C2880
int CCSoundObject::LoadFromAreaStruct(CResGFF *gff, unsigned int *gffStruct)
{
    ResRef res;
    int result = ReadFields(gff, gffStruct, 2);
    int id = CGameObject_data.Get();
    g_clientExoApp->GetModule()->SetNamedSlot(&tagText, id);
    ECBase::ECString text;
    ECBase::ECString::Format(&text, L"(%u)%ls", CGameObject_data.Get(), tagText.c_str());
    return result;
}

// From src/Audio/0x007C2970_CCSoundObject_SaveToStruct.cpp
// FUNCTION: 0x007C2970
void CCSoundObject::SaveToStruct(Gff4::BlockRef *blk)
{
    CCObject::SaveToStruct(blk);
    blk->SetStringById(Gff4::FieldId::SavegameSoundTag, &tagText);
    blk->SetInt32(Gff4::FieldId::SavegameSoundActive, active);
    blk->SetStringById(Gff4::FieldId::SavegameSoundName, &sound);
    blk->SetFloat(Gff4::FieldId::SavegameSoundXPosition, position.x);
    blk->SetFloat(Gff4::FieldId::SavegameSoundYPosition, position.y);
    blk->SetFloat(Gff4::FieldId::SavegameSoundZPosition, position.z);
    blk->SetFloat(Gff4::FieldId::SavegameSoundXOrientation, orientation.x);
    blk->SetFloat(Gff4::FieldId::SavegameSoundYOrientation, orientation.y);
    blk->SetFloat(Gff4::FieldId::SavegameSoundZOrientation, orientation.z);
    blk->SetFloat(Gff4::FieldId::SavegameSoundWOrientation, 1.0f);
    blk->SetFloat(Gff4::FieldId::SavegameSoundVolume, volume);
    blk->SetFloat(Gff4::FieldId::SavegameSoundPitch, pitch);
    blk->SetInt32(Gff4::FieldId::SavegameSoundFadeIn, fadeInMs);
    blk->SetInt32(Gff4::FieldId::SavegameSoundFadeOut, fadeOutMs);
    blk->SetFloat(Gff4::FieldId::SavegameSoundMaxDistanceMult, maxDistanceMult);
    blk->SetFloat(Gff4::FieldId::SavegameSoundConeInside, coneInside);
    blk->SetFloat(Gff4::FieldId::SavegameSoundConeOutside, coneOutside);
    blk->SetFloat(Gff4::FieldId::SavegameSoundConeVolume, coneVolume);
    blk->SetInt32(Gff4::FieldId::SavegameSoundPriority, priority);
    blk->SetInt32(Gff4::FieldId::SavegameSoundOccludable, occludable);
}

// FUNCTION: 0x007C2B20
CCSoundObjectPannable::CCSoundObjectPannable(CCTriggerAudioVolume *owner, int objectId) : CCSoundObject(objectId)
{
    ownerVolume = owner;
    unk4B4 = 1.0f;
    unk4B0 = 1.0f;
    lastListenerPosition = Vector3f();
    positionUpdateTimer = 0.0f;
}

static inline float ReadSaveFloat(Gff4::BlockRef *blk, unsigned int id)
{
    float value;
    memset(&value, 0, sizeof(value));
    return blk->GetFloat(id, value);
}

// FUNCTION: 0x007C2BE0
int CCSoundObject::LoadFromSaveStruct(Gff4::BlockRef *saveStruct)
{
    int ok = CCObject::LoadFromStruct(saveStruct);
    ok |= 1;
    tagText = saveStruct->GetStringById(Gff4::FieldId::SavegameSoundTag, Gff4::ZeroWordDefault<ECBase::ECString>());
    active = saveStruct->GetRawDword(Gff4::FieldId::SavegameSoundActive, 0) != 0;
    sound = saveStruct->GetStringById(Gff4::FieldId::SavegameSoundName, Gff4::ZeroWordDefault<ECBase::ECString>());
    position.x = ReadSaveFloat(saveStruct, Gff4::FieldId::SavegameSoundXPosition);
    position.y = ReadSaveFloat(saveStruct, Gff4::FieldId::SavegameSoundYPosition);
    position.z = ReadSaveFloat(saveStruct, Gff4::FieldId::SavegameSoundZPosition);
    orientation.x = ReadSaveFloat(saveStruct, Gff4::FieldId::SavegameSoundXOrientation);
    orientation.y = ReadSaveFloat(saveStruct, Gff4::FieldId::SavegameSoundYOrientation);
    orientation.z = ReadSaveFloat(saveStruct, Gff4::FieldId::SavegameSoundZOrientation);
    orientation.w = ReadSaveFloat(saveStruct, Gff4::FieldId::SavegameSoundWOrientation);
    volume = ReadSaveFloat(saveStruct, Gff4::FieldId::SavegameSoundVolume);
    pitch = ReadSaveFloat(saveStruct, Gff4::FieldId::SavegameSoundPitch);
    fadeInMs = saveStruct->GetRawDword(Gff4::FieldId::SavegameSoundFadeIn, 0);
    fadeOutMs = saveStruct->GetRawDword(Gff4::FieldId::SavegameSoundFadeOut, 0);
    maxDistanceMult = ReadSaveFloat(saveStruct, Gff4::FieldId::SavegameSoundMaxDistanceMult);
    coneInside = ReadSaveFloat(saveStruct, Gff4::FieldId::SavegameSoundConeInside);
    coneOutside = ReadSaveFloat(saveStruct, Gff4::FieldId::SavegameSoundConeOutside);
    coneVolume = ReadSaveFloat(saveStruct, Gff4::FieldId::SavegameSoundConeVolume);
    priority = saveStruct->GetRawDword(Gff4::FieldId::SavegameSoundPriority, 0);
    occludable = saveStruct->GetRawDword(Gff4::FieldId::SavegameSoundOccludable, 0) != 0;
    int id = CGameObject_data.Get();
    g_clientExoApp->GetModule()->SetNamedSlot(&tagText, id);
    return ok;
}

// FUNCTION: 0x007C2EE0
void CCSoundObjectPannable::AIUpdate(float seconds)
{
    static const float s_placedRearmSeconds = 0.06f;
    // Each step is one percent of 30 ms. The float product rounds differently from 0.0003f.
    static const double s_randomRearmStepSeconds = 0.03f * 0.01f;
    static const double s_randomRearmOffsetSeconds = 0.005f;

    if (eventInstance == 0 || ownerVolume == 0)
        return;
    positionUpdateTimer = seconds + positionUpdateTimer;
    CCSoundObject::AIUpdate(seconds);
    if (SoundManager::Get()->gameMode == 9)
        return;

    Math::Vector4f listener;
    SoundManager::Get()->GetListenerPosition(&listener);

    const Vector3f offset(_mm_sub_ps(_mm_load_ps(&ownerVolume->position.x), _mm_load_ps(&listener.x)));
    const float distanceToOwner = sqrtf(offset.Dot(offset));
    if (!(distanceToOwner - eventInstance->maxDistance > ownerVolume->boundingRadius))
    {
        CCArea *area = GetArea();
        if (area != 0)
        {
            if (area->soundsRegionsAtListener.VectorContains(ownerVolume->CGameObject_data.Get()))
            {
                eventInstance->Set3DPosition(&listener);
                return;
            }
            const Math::Vector4f movement(_mm_sub_ps(listener.v, lastListenerPosition.simd));
            const float distance = Vector3::Magnitude(movement);
            if (positionUpdateTimer >= s_placedRearmSeconds || distance > 4.0f)
            {
                int randomStep = rand() % 100;
                positionUpdateTimer = randomStep * s_randomRearmStepSeconds - s_randomRearmOffsetSeconds;
                if (distance > 0.25f)
                {
                    Math::Vector4f closestPoint(0.0f, 0.0f, 0.0f);
                    lastListenerPosition = Vector3f(listener.v);
                    ownerVolume->GetNearestPointOnOutline(&listener, &closestPoint);
                    closestPoint.z = listener.z;
                    eventInstance->Set3DPosition(&closestPoint);
                    Math::Vector4f direction;
                    Math::Vector4f diff(_mm_sub_ps(listener.v, closestPoint.v));
                    eventInstance->Set3DOrientation(Vector3::Normalized(&direction, &diff));
                    positionUpdateTimer = s_placedRearmSeconds;
                }
            }
        }
    }
}

// FUNCTION: 0x007C3110
void CCSoundObject::AddToArea(CCArea *area)
{
    CCObject::SetLocation(area, &position, 0);
    unsigned int id = CGameObject_data.Get();
    ECBase::ECDynArray<unsigned int> &list = area->soundObjectIds;
    if (list.IndexOf(id) == -1)
    {
        list.push_back(id);
    }
    if (addToArea)
    {
        SetAddToAreaFlag(true);
    }
}

// From src/Audio/0x007C3170_CCSoundObject_SaveTemplate.cpp
// FUNCTION: 0x007C3170
unsigned int CCSoundObject::SaveTemplate(Gff4::RootedFile *schema)
{
    Gff4::Template local(0x31444e53); // SND1
    CCObject::SaveSchema_IdTagPosition(&local, schema);
    AddField(local, Gff4::FieldId::SavegameSoundTag, Gff4::kFieldTypeString);
    AddField(local, Gff4::FieldId::SavegameSoundActive, Gff4::kFieldTypeSint32);
    AddField(local, Gff4::FieldId::SavegameSoundName, Gff4::kFieldTypeString);
    AddField(local, Gff4::FieldId::SavegameSoundXPosition, Gff4::kFieldTypeFloat32);
    AddField(local, Gff4::FieldId::SavegameSoundYPosition, Gff4::kFieldTypeFloat32);
    AddField(local, Gff4::FieldId::SavegameSoundZPosition, Gff4::kFieldTypeFloat32);
    AddField(local, Gff4::FieldId::SavegameSoundXOrientation, Gff4::kFieldTypeFloat32);
    AddField(local, Gff4::FieldId::SavegameSoundYOrientation, Gff4::kFieldTypeFloat32);
    AddField(local, Gff4::FieldId::SavegameSoundZOrientation, Gff4::kFieldTypeFloat32);
    AddField(local, Gff4::FieldId::SavegameSoundWOrientation, Gff4::kFieldTypeFloat32);
    AddField(local, Gff4::FieldId::SavegameSoundVolume, Gff4::kFieldTypeFloat32);
    AddField(local, Gff4::FieldId::SavegameSoundPitch, Gff4::kFieldTypeFloat32);
    AddField(local, Gff4::FieldId::SavegameSoundFadeIn, Gff4::kFieldTypeSint32);
    AddField(local, Gff4::FieldId::SavegameSoundFadeOut, Gff4::kFieldTypeSint32);
    AddField(local, Gff4::FieldId::SavegameSoundMaxDistanceMult, Gff4::kFieldTypeFloat32);
    AddField(local, Gff4::FieldId::SavegameSoundConeInside, Gff4::kFieldTypeFloat32);
    AddField(local, Gff4::FieldId::SavegameSoundConeOutside, Gff4::kFieldTypeFloat32);
    AddField(local, Gff4::FieldId::SavegameSoundConeVolume, Gff4::kFieldTypeFloat32);
    AddField(local, Gff4::FieldId::SavegameSoundPriority, Gff4::kFieldTypeSint32);
    AddField(local, Gff4::FieldId::SavegameSoundOccludable, Gff4::kFieldTypeSint32);
    return schema->AddTemplate(&local);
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
