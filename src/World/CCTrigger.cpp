// The original translation unit of the object 0x00798DB0..0x0079BDA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/WorldPCH.h"
#include "Math/MathEpsilon.h"
#include "SmartData/Attribute.h"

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
#include "CResRef.h"
#include "ResRef.h"
#include "CResGFF.h"
#include "CExoGFF.h"
#include "Gff4/Template.h"
#include "SoundManager.h"
#include <windows.h>
#include "CGameObject.h"
#include "dao_vc8_intrin.h"
#include "Gff4/TypeWord.h"
#include "EffectMatcherVector.h"
#include "EffectList.h"
#include "CCSoundObject.h"
#include "CCTriggerAudioReverb.h"
#include "ECBase/ECString.h"
#include "CCSoundObjectPannable.h"
#include "Gff4/Block.h"
#include "Gff4/Field.h"
#include "Gff4/FieldIds.h"
#include "Gff4/File.h"
#include "Gff4/TemplateView.h"
#include "LocString.h"
#include "Quaternion.h"
#include "AnimBase.h"
#include <string.h>
#include "SaveSchema.h"
#include "PCH/AudioPCH.h"
#include <list>

extern const unsigned char DAT_00B593FE;

#pragma intrinsic(_WriteBarrier)

static inline float LengthXYZ(const Math::Vector4f &v)
{
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

static inline float LengthXYZ(__m128 v)
{
    Math::Vector4f t;
    t.v = v;
    return sqrt(t.x * t.x + t.y * t.y + t.z * t.z);
}

template __declspec(noinline) std::pair<std::list<unsigned int>::iterator, bool>::pair();

static __forceinline void ReverbFromTrigger(CCTriggerAudioReverb *t)
{
    ECBase::ECString s;
    s = t->reverbString;
    SoundManager::Get()->SetReverbPreset(s, 0.0f, -1.0f);
}

template __declspec(noinline) void std::list<unsigned int>::push_back(const unsigned int &value);

// VC8 emits these save template IDs in reverse order in .bss.
int CCTriggerAudioMusicVolume::s_dataClass;
int CCTriggerAudioVolume::s_dataClass;
int CCTriggerAudioReverb::s_dataClass;
int CCTriggerAreaTransition::s_saveTemplate;
int CCTriggerTrap::s_saveTemplate;
int CCTrigger::s_saveTemplate;

// FUNCTION: 0x00745230 Core::ListQueue<unsigned int>::ListRemoveValue

// FUNCTION: 0x00798DB0
void CCTrigger::Update()
{
    unsigned __int64 t = Clock::Microseconds();
    this->objectTimer->Update();
    this->StepCommands((int)t, (int)(t >> 32));
}

static inline float TriggerDotXYZ(const Math::Vector4f &a, const Math::Vector4f &b)
{
    return a.y * b.y + b.x * a.x + a.z * b.z;
}

static inline Math::Vector4f TriggerSubtract(__m128 a, __m128 b)
{
    Math::Vector4f d;
    d.v = _mm_sub_ps(a, b);
    return d;
}

static inline Math::Vector4f TriggerScale(const Math::Vector4f &v, float t)
{
    return Math::Vector4f(t * v.x, t * v.y, t * v.z);
}

// FUNCTION: 0x00798DE0
int CCTrigger::GetNearestPointOnOutline(const Math::Vector4f *point, Math::Vector4f *out)
{
    const Math::Vector4f *__restrict query = point;
    Math::Vector4f *result = out;
    Math::Vector4f best(0.0f, 0.0f, 0.0f);
    float bestDistance = 10000.0f;
    // Exe quirk: compares against cachedQuery, which GetNearestPointOnOutline never writes
    // (only cachedNearest is updated at 0x00798FF4).
    if (Vector3::Equals(reinterpret_cast<const Vector3 *>(point), reinterpret_cast<const Vector3 *>(&cachedQuery)))
    {
        result->v = _mm_load_ps(&cachedNearest.x);
        return true;
    }

    const int count = outlineCount;
    int i = 0;
    if (count > 0)
    {
        const unsigned *indices = outlineIndices;

        do
        {
            const unsigned index = indices[i];
            const int next = i != count - 1 ? i + 1 : 0;
            // Unused, as in the original: without it VC8 allocates this in edi, not esi.
            Vector3f *vertices = points;
            Math::Vector4f delta;
            delta = TriggerSubtract(query->v, points[index].simd);
            Math::Vector4f edge;
            edge = TriggerSubtract(points[indices[next]].simd, points[index].simd);
            const float t = TriggerDotXYZ(edge, delta) / TriggerDotXYZ(edge, edge);
            Math::Vector4f nearest;
            if (t > 1.0f)
            {
                nearest.v = _mm_add_ps(points[index].simd, edge.v);
            }
            else if (t < 0.0f)
            {
                nearest.v = points[index].simd;
            }
            else
            {
                Math::Vector4f offset = TriggerScale(edge, t);
                nearest.v = _mm_add_ps(points[index].simd, offset.v);
            }
            Math::Vector4f error;
            error.v = _mm_sub_ps(query->v, nearest.v);
            float distance = sqrtf(TriggerDotXYZ(error, error));
            if (distance < bestDistance)
            {
                bestDistance = distance;
                best.v = nearest.v;
            }
        } while (++i < outlineCount);
    }
    _mm_store_ps(&cachedNearest.x, best.v);
    result->v = best.v;
    return true;
}

// FUNCTION: 0x00799010
void CCTrigger::GetBoundingBox(float *minX, float *minY, float *maxX, float *maxY)
{
    if (this->minX == this->maxX && this->minY == this->maxY)
    {
        Vector3f *vertices = this->points;
        this->minX = vertices->x;
        this->minY = vertices->y;
        this->maxX = vertices->x;
        this->maxY = vertices->y;
        for (int i = 1; i < this->pointCount; ++i)
        {
            Vector3f *vertex = vertices + i;
            if (vertex->x < this->minX)
            {
                this->minX = vertex->x;
            }
            if (vertex->y < this->minY)
            {
                this->minY = vertex->y;
            }
            if (vertex->x > this->maxX)
            {
                this->maxX = vertex->x;
            }
            if (vertex->y > this->maxY)
            {
                this->maxY = vertex->y;
            }
        }
    }
    *minX = this->minX;
    *minY = this->minY;
    *maxX = this->maxX;
    *maxY = this->maxY;
}

// FUNCTION: 0x00799130
int CCTrigger::ContainsPoint(const float *point)
{
    int crossings = 0;
    int i = 0;
    if (outlineCount > 0)
    {
        Vector3f *vertices = points;
        do
        {
            unsigned a = outlineIndices[i];
            unsigned b = outlineIndices[i != outlineCount - 1 ? i + 1 : 0];
            if (points[b].x != points[a].x)
            {
                float slope = (points[b].y - points[a].y) / (points[b].x - points[a].x);
                float yAt = points[a].y - (points[a].x - point[0]) * slope;
                float px = point[0];
                if (yAt > point[1])
                {
                    if (fabs(points[b].y - points[a].y) > fabs(points[b].x - points[a].x))
                    {
                        if (points[b].y > points[a].y)
                        {
                            if (points[a].y <= yAt && points[b].y > yAt)
                                ++crossings;
                        }
                        else if (points[a].y > points[b].y)
                        {
                            if (points[b].y < yAt && points[a].y >= yAt)
                                ++crossings;
                        }
                    }
                    else
                    {
                        if (points[b].x > points[a].x)
                        {
                            if (px >= points[a].x && points[b].x > px)
                                ++crossings;
                        }
                        else if (points[a].x > points[b].x)
                        {
                            if (px > points[b].x && points[a].x >= px)
                                ++crossings;
                        }
                    }
                }
            }
            if (points[b].x == point[0] && (points[b].y > point[1] || points[a].y >= point[1]))
                ++crossings;
            ++i;
        } while (i < outlineCount);
    }
    return crossings % 2 == 1;
}

// From src/Audio/0x00799350_CCTriggerAudioMusicVolume_SetEnterState.cpp
// FUNCTION: 0x00799350
void CCTriggerAudioMusicVolume::SetEnterState(int enterState)
{
    this->enterState = enterState;
    if (controlledCreatureInside)
    {
        OnEnter(true);
    }
}

// From src/Audio/0x00799380_CCTriggerAudioMusicVolume_OnEnter.cpp
// FUNCTION: 0x00799380
void CCTriggerAudioMusicVolume::OnEnter(bool controlled)
{
    if (controlled)
    {
        float state = (float)enterState;
        (SoundManager::Get())->SetMusicIntensity(state, enterStateDelaySeconds);
        controlledCreatureInside = 1;
    }
}

// FUNCTION: 0x007993C0
int CCTrigger::ReadFields(CResGFF *gff, unsigned int *structHandle, unsigned int flags)
{
    int success;
    CCObject::ReadFields(gff, structHandle, flags);
    SetTag(&gff->ReadFieldCExoString(structHandle, "Tag", &success, L""));
    unsigned creator = creatorId;
    this->creatorId = gff->ReadFieldDWORD(structHandle, "CreatorId", &success, creator);
    int oneShot = trapOneShot;
    this->trapOneShot = gff->ReadFieldBYTE(structHandle, "TrapOneShot", &success, oneShot);
    {
        ECBase::ECString linked;
        {
            linked = gff->ReadFieldCExoString(structHandle, "LinkedTo", &success, L"");
        }
        if (success == 1)
        {
            this->linkedTo = linked;
        }
        this->linkedToFlags = gff->ReadFieldBYTE(structHandle, "LinkedToFlags", &success, 0);
        unsigned int autoRemove = gff->ReadFieldBYTE(structHandle, "AutoRemoveKey", &success, 0);
        if (success == 1)
        {
            this->autoRemoveKey = autoRemove;
        }
        {
            this->keyName = gff->ReadFieldCExoString(structHandle, "KeyName", &success, L"");
        }
        this->cursor = gff->ReadFieldBYTE(structHandle, "Cursor", &success, 0);
        float highlight = gff->ReadFieldFLOAT(structHandle, "HighlightHeight", &success, 0.1f);
        if (highlight > 0.0f)
        {
            this->highlightHeight = highlight;
        }
        CResGFF::ListRef list;
        if (gff->GetList(&list, structHandle, "Geometry") != 0)
        {
            unsigned int count = gff->GetListCount(&list);
            this->pointCount = count;
            this->outlineCount = count;
            if (this->points != 0)
            {
                delete[] this->points;
                this->points = 0;
            }
            if (this->outlineIndices != 0)
            {
                delete[] this->outlineIndices;
                this->outlineIndices = 0;
            }
            Vector3f *pts = new Vector3f[this->pointCount];
            this->points = pts;
            this->outlineIndices = new unsigned int[this->pointCount];
            int i = 0;
            if (this->pointCount > 0)
            {
                do
                {
                    unsigned int elem;
                    if (gff->GetListElement(&elem, &list, i) != 0 && gff->GetStructType(&elem) == 3)
                    {
                        Math::Vector4f p;
                        p.x = gff->ReadFieldFLOAT(&elem, "XPoint", &success, 0.0f);
                        p.y = gff->ReadFieldFLOAT(&elem, "YPoint", &success, 0.0f);
                        p.z = gff->ReadFieldFLOAT(&elem, "ZPoint", &success, 0.0f);
                        __m128 point = p.v;
                        __m128 origin = position.v;
                        __m128 *target = &this->points[i].simd;
                        *target = _mm_add_ps(origin, point);
                        this->outlineIndices[i] = i;
                    }
                    ++i;
                } while (i < this->pointCount);
            }
        }
        this->vf64();
    }
    return 1;
}

// FUNCTION: 0x00799850
void CCTrigger::RaiseEnterOrExitEvent(unsigned char enter, int creatorId, int targetId, int abilityId,
                                      unsigned char runNow)
{
    CCObject::RaiseEnterOrExitEvent(enter, creatorId, targetId, abilityId, runNow);
    bool controlled = false;
    CCCreature *c = g_clientExoApp->GetCreatureById(targetId);
    if (c != 0)
    {
        controlled = c->IsControlled();
    }
    if (enter)
    {
        this->OnEnter(controlled);
        return;
    }
    this->OnExit(controlled);
}

// From src/World/0x007998C0_CCTriggerTrap_ReadFields.cpp
// FUNCTION: 0x007998C0
int CCTriggerTrap::ReadFields(CResGFF *gff, unsigned int *structHandle, unsigned int flags)
{
    CCTrigger::ReadFields(gff, structHandle, flags);
    int success;
    trapDisarmable = gff->ReadFieldBYTE(structHandle, "TrapDisarmable", &success, 0);
    trapDetectable = gff->ReadFieldBYTE(structHandle, "TrapDetectable", &success, 0);
    trapDisarm = gff->ReadFieldBYTE(structHandle, "TrapDisarm", &success, 0);
    trapDetection = gff->ReadFieldBYTE(structHandle, "TrapDetection", &success, 0);
    cursor = 0;
    this->vf64();
    return true;
}

// From src/World/0x00799970_CCTriggerAreaTransition_ReadFields.cpp
// FUNCTION: 0x00799970
int CCTriggerAreaTransition::ReadFields(CResGFF *gff, unsigned int *structHandle, unsigned int flags)
{
    CCTrigger::ReadFields(gff, structHandle, flags);
    int success;
    loadScreenId = gff->ReadFieldWORD(structHandle, "LoadScreenID", &success, 0);
    return 1;
}

// From src/Audio/0x007999B0_CCTriggerAudioReverb_ReadFields.cpp
// FUNCTION: 0x007999B0
int CCTriggerAudioReverb::ReadFields(CResGFF *gff, unsigned int *gffStruct, unsigned int mode)
{
    int success;
    {
        this->reverbString = gff->ReadFieldCExoString(gffStruct, "ReverbPreset", &success, L"");
    }
    this->priority = gff->ReadFieldINT(gffStruct, "Priority", &success, 0);
    return CCTrigger::ReadFields(gff, gffStruct, mode);
}

// From src/Audio/0x00799A80_CCTriggerAudioMusicVolume_OnExit.cpp
// FUNCTION: 0x00799A80
void CCTriggerAudioMusicVolume::OnExit(bool controlled)
{
    if (controlled)
    {
        if (g_clientExoApp->GetGameMode() != 9)
        {
            float state = (float)exitState;
            (SoundManager::Get())->SetMusicIntensity(state, exitStateDelaySeconds);
            controlledCreatureInside = 0;
        }
    }
}

// From src/Audio/0x00799AD0_CCTriggerAudioMusicVolume_ReadFields.cpp
// FUNCTION: 0x00799AD0
int CCTriggerAudioMusicVolume::ReadFields(CResGFF *gff, unsigned int *gffStruct, unsigned int mode)
{
    int success;
    enterState = gff->ReadFieldINT(gffStruct, "EnterState", &success, 0);
    exitState = gff->ReadFieldINT(gffStruct, "ExitState", &success, 0);
    enterStateDelaySeconds = gff->ReadFieldINT(gffStruct, "EnterStateDelay", &success, 0) * 0.001f;
    exitStateDelaySeconds = gff->ReadFieldINT(gffStruct, "ExitStateDelay", &success, 0) * 0.001f;
    if (success != 0)
    {
        if (CCTrigger::ReadFields(gff, gffStruct, mode) != 0)
        {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: 0x00799B90
void CCTriggerAudioVolume::WriteSoundListToSave(Gff4::BlockRef *blockRef)
{
    Gff4::BlockRef list;
    Gff4::BlockRef elem;

    blockRef->GetStructListField(&list, Gff4::FieldId::SavegameAreaTriggerSounds);
    if (list.block != 0)
    {
        list.ResizeList(sounds.count);
        unsigned int index = 0;
        if (sounds.count > 0)
        {
            do
            {
                list.GetStructListElement(&elem, index);
                CCSoundObject *obj = g_clientExoApp->GetSoundObjectById(sounds[index]);
                if (obj != 0)
                {
                    obj->SaveToStruct(&elem);
                }
                ++index;
            } while (index < sounds.count);
        }
    }
}

// FUNCTION: 0x00799C30
void Gff4::BlockRef::SetListElementVector3(unsigned int index, const float *vec3)
{
    Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        unsigned int sz = block->file->GetTypeSizeFwd(TypeWord(offset));
        child->WriteVector4AlignedAt(sz * index + 4, reinterpret_cast<__m128 *>(const_cast<float *>(vec3)));
    }
}

// FUNCTION: 0x00799C80
int CCTrigger::LoadTemplate(const ResRef *templateStruct, bool flag, int unused)
{
    unsigned int root;
    CExoGFF *gff = new CExoGFF(templateStruct, 0x7f0);
    if (gff->loaded == 0)
    {
        delete gff;
        ECBase::ECString msg;
        ECBase::ECString name;
        templateStruct->ToString(&name);
        ECBase::ECString::Format(&msg, L"Trigger template %s doesn't exist.\n", name.c_str());
        return 0;
    }
    gff->GetRootStruct(&root);
    wsA = templateStruct->ToCString();
    this->ReadFields(gff, &root, flag ? 9u : 1u);
    delete gff;
    return 1;
}

// FUNCTION: 0x00799E10
void CCTrigger::SaveToStruct(Gff4::BlockRef *saveStruct)
{
    CCObject::SaveToStruct(saveStruct);
    int value = this->GetTriggerKind();
    saveStruct->SetInt32(Gff4::FieldId::SavegameAreaTriggerType, value);
    Gff4::BlockRef blk;
    saveStruct->GetStructFieldRef(&blk, Gff4::FieldId::SavegameAreaTriggerGeometry);
    if (blk.block != 0 && this->points != 0)
    {
        Math::Vector4f origin;
        origin.x = this->position.x;
        origin.y = this->position.y;
        origin.z = this->position.z;
        Gff4::BlockRef *ref = &blk;
        ref->ResizeList(this->pointCount);
        unsigned int index = 0;
        if (0 < this->pointCount)
        {
            do
            {
                Math::Vector4f d;
                d.v = _mm_sub_ps(this->points[index].simd, origin.v);
                ref->SetListElementVector3(index, &d.x);
                ++index;
            } while ((int)index < this->pointCount);
        }
    }
}

// From src/World/0x00799EE0_CCTriggerTrap_SaveToStruct.cpp
// FUNCTION: 0x00799EE0
void CCTriggerTrap::SaveToStruct(Gff4::BlockRef *saveStruct)
{
    Gff4::BlockRef *blk = saveStruct;
    CCTrigger::SaveToStruct(saveStruct);
    blk->SetUInt8(Gff4::FieldId::SavegameAreaTriggerDisarmable, trapDisarmable);
    blk->SetUInt8(Gff4::FieldId::SavegameAreaTriggerDetectable, trapDetectable);
    blk->SetInt32(Gff4::FieldId::SavegameAreaTriggerDCDetectCheck, trapDetection);
    blk->SetInt32(Gff4::FieldId::SavegameAreaTriggerDCDisarmCheck, trapDisarm);
    int owner = trapOwnerId;
    blk->SetInt32(Gff4::FieldId::SavegameAreaTriggerLastDisarmed, owner);
}

// From src/World/0x00799F70_CCTriggerAreaTransition_SaveToStruct.cpp
// FUNCTION: 0x00799F70
void CCTriggerAreaTransition::SaveToStruct(Gff4::BlockRef *saveStruct)
{
    CCTrigger::SaveToStruct(saveStruct);
    saveStruct->SetInt32(Gff4::FieldId::SavegameAreaTriggerLoadScreen, loadScreenId);
}

// From src/Audio/0x00799FA0_CCTriggerAudioMusicVolume_SaveToStruct.cpp
// FUNCTION: 0x00799FA0
void CCTriggerAudioMusicVolume::SaveToStruct(Gff4::BlockRef *blockRef)
{
    CCTrigger::SaveToStruct(blockRef);
    blockRef->SetInt32(Gff4::FieldId::SavegameAreaTriggerMusicVolumeEnterState, this->enterState);
    blockRef->SetInt32(Gff4::FieldId::SavegameAreaTriggerMusicVolumeExitState, this->exitState);
    blockRef->SetFloat(Gff4::FieldId::SavegameAreaTriggerMusicVolumeEnterStateDelay, this->enterStateDelaySeconds);
    blockRef->SetFloat(Gff4::FieldId::SavegameAreaTriggerMusicVolumeExitStateDelay, this->exitStateDelaySeconds);
}

// FUNCTION: 0x0079A000
int CCTriggerAudioVolume::ReadSoundList(CResGFF *gff, unsigned int *gffStruct)
{
    unsigned int count;
    unsigned int i;
    unsigned int elem;
    int success;
    CResGFF::ListRef list;
    if (gff->GetList(&list, gffStruct, "SoundList") != 0)
    {
        count = gff->GetListCount(&list);
        sounds.Resize(count);
        i = 0;
        if (i < count)
        {
            do
            {
                if (gff->GetListElement(&elem, &list, i) != 0 && gff->GetStructType(&elem) == 6)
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
                            sounds[i] = v;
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

// FUNCTION: 0x0079A190 Core::ListQueue<unsigned int>::DerefValidListIterator

// FUNCTION: 0x0079A1D0
int CCTrigger::Load(CResGFF *gff, unsigned int *gffStruct, Gff4::BlockRef *mode)
{
    ResRef templateRef;
    int result = 0;
    this->vf68();
    if (mode->block != 0)
    {
        templateRef.CopyLowered(CResRef(mode->GetStringById(Gff4::FieldId::TemplateResRef, L"")));
        if (templateRef.IsNotEmpty())
        {
            result = this->LoadTemplate(&templateRef, true, 0);
        }
        result |= this->LoadFromStruct(mode);
    }
    else if (gff != 0)
    {
        int success;
        templateRef.CopyLowered(gff->ReadFieldCResRef(gffStruct, "TemplateResRef", &success, ResRef("")));
        if (success != 0)
        {
            result = this->LoadTemplate(&templateRef, false, 0);
        }
        result |= this->ReadFields(gff, gffStruct, 2);
    }
    int id = CGameObject_data.Get();
    g_clientExoApp->GetModule()->SetNamedSlot(&this->tagText, id);
    ECBase::ECString text;
    ECBase::ECString::Format(&text, L"(%u)%ls", CGameObject_data.Get(), tagText.c_str());
    this->vf70(text.c_str());
    this->vf64();
    return result;
}

// FUNCTION: 0x0079A450
void CCTriggerAudioReverb::SaveToStruct(Gff4::BlockRef *blockRef)
{
    CCTrigger::SaveToStruct(blockRef);
    blockRef->SetStringById(Gff4::FieldId::SavegameAreaTriggerReverbPreset, &this->reverbString);
}

// FUNCTION: 0x0079A480
int CCTriggerAudioMusicVolume::Load(CResGFF *gff, unsigned int *gffStruct, Gff4::BlockRef *mode)
{
    return CCTrigger::Load(gff, gffStruct, mode);
}

// FUNCTION: 0x0079A490
int CCTriggerAudioVolume::Load(CResGFF *gff, unsigned int *gffStruct, Gff4::BlockRef *mode)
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
                    diff.v = _mm_sub_ps(a, p->simd);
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
void CCTriggerAudioVolume::SaveToStruct(Gff4::BlockRef *blockRef)
{
    CCTriggerAudioReverb::SaveToStruct(blockRef);
    WriteSoundListToSave(blockRef);
}

// FUNCTION: 0x0079A620
int CCTriggerAudioVolume::LoadSoundListFromSave(Gff4::BlockRef *blockRef)
{
    Gff4::BlockRef list;
    Gff4::BlockRef elem;

    if (blockRef->block != 0)
    {
        blockRef->GetStructListField(&list, Gff4::FieldId::SavegameAreaTriggerSounds);
        unsigned int count = list.GetListCount();
        sounds.Resize(count);
        unsigned int index = 0;
        if (index < count)
        {
            const unsigned int invalidId = 0xffffffff;
            do
            {
                list.GetStructListElement(&elem, index);
                int objId = elem.GetRawDword(Gff4::FieldId::ObjectID, invalidId);
                CCSoundObject *obj = new CCSoundObjectPannable(this, objId);
                if (obj != 0)
                {
                    if (obj->LoadFromSaveStruct(&elem) != 0)
                    {
                        obj->SetPosition(&position, false);
                        unsigned int id = obj->CGameObject_data.Get();
                        sounds[index] = id;
                    }
                    else
                    {
                        delete obj;
                    }
                }
                ++index;
            } while (index < count);
        }
        return 1;
    }
    return 0;
}

// From src/Resources/0x0079A770_Gff4_BlockRef_GetListElementVector3.cpp
// FUNCTION: 0x0079A770
Math::Vector4f *Gff4::BlockRef::GetListElementVector3(Math::Vector4f *out, unsigned int index)
{
    Gff4::Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        unsigned int size = block->file->GetTypeSizeFwd(TypeWord(offset));
        child->ReadVector3Checked(out, size * index + 4, TypeWord(offset));
        return out;
    }
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    return out;
}

// FUNCTION: 0x0079A7E0
int CCTrigger::LoadFromStruct(Gff4::BlockRef *saveStruct)
{
    if (saveStruct->block != 0)
    {
        this->spawnHandled = 1;
        CCObject::LoadFromStruct(saveStruct);
        Gff4::BlockRef local;
        saveStruct->GetStructFieldRef(&local, Gff4::FieldId::SavegameAreaTriggerGeometry);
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
                local.GetListElementVector3(&out, i);
                (*(Vector3f *volatile *)&this->points)[i].simd = _mm_add_ps(out.v, tmp.v);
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
int CCTriggerTrap::LoadFromStruct(Gff4::BlockRef *saveStruct)
{
    if (saveStruct->block != 0)
    {
        CCTrigger::LoadFromStruct(saveStruct);
        return 1;
    }
    return 0;
}

// From src/Audio/0x0079A9D0_CCTriggerAudioReverb_LoadFromStruct.cpp
// FUNCTION: 0x0079A9D0
int CCTriggerAudioReverb::LoadFromStruct(Gff4::BlockRef *blockRef)
{
    if (blockRef->block != 0)
    {
        CCTrigger::LoadFromStruct(blockRef);
        this->reverbString = blockRef->GetStringById(Gff4::FieldId::SavegameAreaTriggerReverbPreset, L"");
        return 1;
    }
    return 0;
}

// From src/Audio/0x0079AAA0_CCTriggerAudioMusicVolume_LoadFromStruct.cpp
// FUNCTION: 0x0079AAA0
int CCTriggerAudioMusicVolume::LoadFromStruct(Gff4::BlockRef *blockRef)
{
    Gff4::BlockRef *br = blockRef;
    if (blockRef->block != 0)
    {
        CCTrigger::LoadFromStruct(blockRef);
        enterState = br->GetRawDword(Gff4::FieldId::SavegameAreaTriggerMusicVolumeEnterState, 0);
        exitState = br->GetRawDword(Gff4::FieldId::SavegameAreaTriggerMusicVolumeExitState, 0);
        enterStateDelaySeconds = br->GetFloat(Gff4::FieldId::SavegameAreaTriggerMusicVolumeEnterStateDelay, 0.0f);
        exitStateDelaySeconds = br->GetFloat(Gff4::FieldId::SavegameAreaTriggerMusicVolumeExitStateDelay, 0.0f);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x0079AB40
int CCTriggerAudioVolume::LoadFromStruct(Gff4::BlockRef *saveStruct)
{
    if (saveStruct->block != 0)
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
            area->reverbStack.Top(&it);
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

// FUNCTION: 0x0079ACF0
void CCTrigger::RemoveFromArea()
{
    CCArea *area = this->Area();
    if (area != 0)
    {
        unsigned int id = CGameObject_data.Get();
        area->triggerAndAreaOfEffectIds.RemoveValue(id);
        id = CGameObject_data.Get();
        if (area->trapIds.VectorContains(id) == true)
        {
            id = CGameObject_data.Get();
            area->trapIds.RemoveValue(id);
        }
    }
    CCObject::RemoveFromArea();
}

// From src/Audio/0x0079AD70_CCTriggerAudioVolume_RemoveFromArea.cpp
// FUNCTION: 0x0079AD70
void CCTriggerAudioVolume::RemoveFromArea()
{
    CCTrigger::RemoveFromArea();
    unsigned int n = sounds.Size();
    for (unsigned int i = 0; i < n; ++i)
    {
        CCSoundObject *obj = g_clientExoApp->GetSoundObjectById(sounds[i]);
        obj->RemoveFromArea();
    }
}

// FUNCTION: 0x0079ADD0
CCTrigger::~CCTrigger()
{
    g_clientExoApp->aiMaster->ClearAILevel(this);
    CCModule *m = g_clientExoApp->GetModule();
    if (m != 0)
    {
        m->RemoveNamedSlot(&this->tagText, CGameObject_data.Get());
    }
    if (this->GetArea() != 0)
    {
        this->RemoveFromArea();
    }
    CCObject::ReleaseAnimation();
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
    g_clientExoApp->aiMaster->ClearAILevel(this);
}

// FUNCTION: 0x0079AF20
inline int CCTrigger::GetDataClass()
{
    return s_saveTemplate;
}

// FUNCTION: 0x0079AF30
inline CCObject *CCObject::AsObject()
{
    return this;
}

// FUNCTION: 0x0079AF50
CCTriggerAudioReverb::~CCTriggerAudioReverb()
{
    CCArea *area = this->GetArea();
    if (area != 0)
    {
        unsigned int v = CGameObject_data.Get();
        area->reverbStack.ListRemoveValue(&v);
    }
}

// FUNCTION: 0x0079B010
inline int CCTriggerAudioReverb::GetDataClass()
{
    return s_dataClass;
}

// FUNCTION: 0x0079B0B0
CCTrigger::CCTrigger()
    : CCObject(DAT_00B593FE, -1), linkedToFlags(0), autoRemoveKey(0), trapOneShot(1), cursor(0), highlightHeight(0.1f),
      pointCount(0), points(0), outlineCount(0), outlineIndices(0), pad49C(0), creatorId(-1), unk4A4(-1), unk4A8(-1),
      reserved4AC(0), trackedIds4B0(0), minX(0.0f), maxX(0.0f), minY(0.0f), maxY(0.0f), reserved4D0(0),
      cachedQuery(0.0f, 0.0f, 0.0f), cachedNearest(0.0f, 0.0f, 0.0f), spawnHandled(0)
{
    g_clientExoApp->aiMaster->SetAILevel(this, 0);
}

// From src/World/0x0079B230_CCTriggerTrap_CCTriggerTrap.cpp
// FUNCTION: 0x0079B230
CCTriggerTrap::CCTriggerTrap()
{
    trapDetectable = 1;
    trapDisarmable = 1;
    trapDetection = 0;
    trapDisarm = 0;
    trapOwnerId = -1;
}

// From src/World/0x0079B290_CCTriggerTrap_GetDataClass.cpp
// FUNCTION: 0x0079B290
inline int CCTriggerTrap::GetDataClass()
{
    return s_saveTemplate;
}

// From src/World/0x0079B2C0_CCTriggerAreaTransition_CCTriggerAreaTransition.cpp
// FUNCTION: 0x0079B2C0
CCTriggerAreaTransition::CCTriggerAreaTransition()
{
    this->loadScreenId = 0;
}

// From src/World/0x0079B300_CCTriggerAreaTransition_GetDataClass.cpp
// FUNCTION: 0x0079B300
inline int CCTriggerAreaTransition::GetDataClass()
{
    return s_saveTemplate;
}

// FUNCTION: 0x0079B340
CCTriggerAudioReverb::CCTriggerAudioReverb()
{
    priority = 0;
}

// FUNCTION: 0x0079B3D0
void CCTriggerAudioReverb::OnEnter(bool controlled)
{
    if (controlled)
    {
        float time = -1.0f;
        float unused = 0.0f;
        SoundManager::Get()->SetReverbPreset(this->reverbString, unused, time);
        CCArea *area = this->GetArea();
        if (area != 0)
        {
            unsigned int v = this->CGameObject_data.Get();
            area->reverbStack.push_back(v);
        }
    }
}

// FUNCTION: 0x0079B440
CCTriggerAudioMusicVolume::CCTriggerAudioMusicVolume()
{
    enterStateDelaySeconds = 0.0f;
    enterState = 0;
    exitStateDelaySeconds = 0.0f;
    exitState = 0;
    controlledCreatureInside = 0;
}

// From src/Audio/0x0079B4A0_CCTriggerAudioMusicVolume_GetDataClass.cpp
// FUNCTION: 0x0079B4A0
inline int CCTriggerAudioMusicVolume::GetDataClass()
{
    return s_dataClass;
}

// FUNCTION: 0x0079B550
CCTriggerAudioVolume::CCTriggerAudioVolume() : boundingRadius(0.0f), sounds(0)
{
    unk534 = 4.0f;
}

// FUNCTION: 0x0079B5F0
inline int CCTriggerAudioVolume::GetDataClass()
{
    return s_dataClass;
}

// FUNCTION: 0x0079B6B0
void CCTrigger::SetLocation(CCArea *area, const Math::Vector4f *position, int flag)
{
    if (area != 0)
    {
        if (this->AsTriggerAudioReverb() == 0)
        {
            if (this->AsTriggerAudioVolume() == 0)
            {
                void *id = (void *)this->CGameObject_data.Get();
                // pushed through the pointer vector's push_back (0x006F1340, emitted
                // here): ChunkPool.h's out-of-line vector<unsigned int>::push_back
                // declaration changes this frame
                reinterpret_cast<std::vector<CCArea *> *>(&area->triggerAndAreaOfEffectIds)->push_back((CCArea *)id);
            }
        }
        int handled = this->spawnHandled;
        if (!handled)
        {
            if (this->IsEventEnabled(3) == 1)
            {
                CScriptEvent *ev = new CScriptEvent();
                ev->type = 3;
                g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, (int)this->CGameObject_data.Get(),
                                                            (int)this->CGameObject_data.Get(), 10, ev);
            }
        }
        this->spawnHandled = 1;
        CCObject::SetLocation(area, position, flag);
    }
}

// From src/Audio/0x0079B7D0_CCTriggerAudioVolume_SetLocation.cpp
// FUNCTION: 0x0079B7D0
void CCTriggerAudioVolume::SetLocation(CCArea *area, const Math::Vector4f *position, int flag)
{
    CCTrigger::SetLocation(area, position, flag);
    unsigned int count = sounds.Size();
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            CCSoundObject *so = g_clientExoApp->GetSoundObjectById(sounds[i]);
            so->AddToArea(area);
            ++i;
        } while (i < count);
    }
}

// ICF-folded with CCItem::ReleaseAnimation (0x00752B80)
void CCObject::ReleaseAnimation()
{
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        anim->Unload();
    }
}

// Identical body folded by /OPT:ICF into CCTriggerTrap::LoadFromStruct (0x0079A9B0).
int CCTriggerAreaTransition::LoadFromStruct(Gff4::BlockRef *saveStruct)
{
    if (saveStruct->block != 0)
    {
        CCTrigger::LoadFromStruct(saveStruct);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x0079B840
void CCTrigger::DefineSaveStruct(Gff4::Template *templ, Gff4::RootedFile *registry)
{
    CCObject::SaveSchema_IdTagPosition(templ, registry);
    CCObject::SaveSchema_Orientation(templ, registry);
    CCObject::SaveSchema_TemplateResRef(templ, registry);
    CCObject::SaveSchema_Active(templ, registry);
    SaveSchema::AddObjectEventScriptField(templ, registry);
    SaveSchema::AddCommandListAndActionQueueFields(templ, registry);
    CCObject::SaveSchema_ScriptVarTable(templ, registry);
    templ->AddField(Gff4::FieldId::SavegameAreaTriggerType, Gff4::FieldType(5));
    templ->AddField(Gff4::FieldId::SavegameAreaTriggerGeometry, Gff4::FieldType(0x8000000a));
}

// From src/World/0x0079B8B0_CCTriggerTrap_DefineSaveStruct.cpp
// FUNCTION: 0x0079B8B0
void CCTriggerTrap::DefineSaveStruct(Gff4::Template *templ, Gff4::RootedFile *registry)
{
    CCTrigger::DefineSaveStruct(templ, registry);
    templ->AddField(Gff4::FieldId::SavegameAreaTriggerDetectable, Gff4::FieldType(0));
    templ->AddField(Gff4::FieldId::SavegameAreaTriggerDisarmable, Gff4::FieldType(0));
    templ->AddField(Gff4::FieldId::SavegameAreaTriggerDCDetectCheck, Gff4::FieldType(5));
    templ->AddField(Gff4::FieldId::SavegameAreaTriggerDCDisarmCheck, Gff4::FieldType(5));
    templ->AddField(Gff4::FieldId::SavegameAreaTriggerLastDisarmed, Gff4::FieldType(5));
}

// From src/World/0x0079B930_CCTriggerAreaTransition_DefineSaveStruct.cpp
// FUNCTION: 0x0079B930
void __cdecl CCTriggerAreaTransition::DefineSaveStruct(Gff4::Template *templ, Gff4::RootedFile *registry)
{
    CCTrigger::DefineSaveStruct(templ, registry);
    templ->AddField(Gff4::FieldId::SavegameAreaTriggerLoadScreen, Gff4::FieldType(5));
}

// From src/Audio/0x0079B960_CCTriggerAudioReverb_DefineSaveStruct.cpp
// FUNCTION: 0x0079B960
void CCTriggerAudioReverb::DefineSaveStruct(Gff4::Template *templ, Gff4::RootedFile *registry)
{
    CCTrigger::DefineSaveStruct(templ, registry);
    templ->AddField(Gff4::FieldId::SavegameAreaTriggerReverbPreset, Gff4::FieldType(0xe));
}

// From src/Audio/0x0079B990_CCTriggerAudioMusicVolume_DefineSaveStruct.cpp
// FUNCTION: 0x0079B990
void __cdecl CCTriggerAudioMusicVolume::DefineSaveStruct(Gff4::Template *templ, Gff4::RootedFile *registry)
{
    CCTrigger::DefineSaveStruct(templ, registry);
    templ->AddField(Gff4::FieldId::SavegameAreaTriggerMusicVolumeEnterState, Gff4::FieldType(5));
    templ->AddField(Gff4::FieldId::SavegameAreaTriggerMusicVolumeExitState, Gff4::FieldType(5));
    templ->AddField(Gff4::FieldId::SavegameAreaTriggerMusicVolumeEnterStateDelay, Gff4::FieldType(8));
    templ->AddField(Gff4::FieldId::SavegameAreaTriggerMusicVolumeExitStateDelay, Gff4::FieldType(8));
}

// FUNCTION: 0x0079BA00
void __cdecl CCTriggerAudioVolume::DefineSaveStruct(Gff4::Template *templ, Gff4::RootedFile *registry)
{
    CCTriggerAudioReverb::DefineSaveStruct(templ, registry);
    templ->AddField(Gff4::FieldId::SavegameAreaTriggerSounds,
                    Gff4::FieldType(CCSoundObject::SaveTemplate(registry) | 0xc0000000));
}

// FUNCTION: 0x0079BA40
void CCTrigger::RegisterSaveStruct(Gff4::RootedFile *registry)
{
    Gff4::Template b(0x52475254);
    DefineSaveStruct(&b, registry);
    s_saveTemplate = registry->AddTemplate(&b);
}

// From src/World/0x0079BAD0_CCTriggerTrap_RegisterSaveStruct.cpp
// FUNCTION: 0x0079BAD0
void CCTriggerTrap::RegisterSaveStruct(Gff4::RootedFile *registry)
{
    Gff4::Template t(0x50545254);
    DefineSaveStruct(&t, registry);
    s_saveTemplate = registry->AddTemplate(&t);
}

// From src/World/0x0079BB60_CCTriggerAreaTransition_RegisterSaveStruct.cpp
// FUNCTION: 0x0079BB60
void __cdecl CCTriggerAreaTransition::RegisterSaveStruct(Gff4::RootedFile *registry)
{
    Gff4::Template fr(0x54415254);
    CCTriggerAreaTransition::DefineSaveStruct(&fr, registry);
    CCTriggerAreaTransition::s_saveTemplate = registry->AddTemplate(&fr);
}

// FUNCTION: 0x0079BBF0
void __cdecl CCTriggerAudioReverb::RegisterSaveStruct(Gff4::RootedFile *registry)
{
    Gff4::Template buf(0x52415254);
    CCTriggerAudioReverb::DefineSaveStruct(&buf, registry);
    CCTriggerAudioReverb::s_dataClass = registry->AddTemplate(&buf);
}

// From src/Audio/0x0079BC80_CCTriggerAudioMusicVolume_RegisterSaveStruct.cpp
// FUNCTION: 0x0079BC80
void __cdecl CCTriggerAudioMusicVolume::RegisterSaveStruct(Gff4::RootedFile *registry)
{
    Gff4::Template fr(0x4d415254);
    CCTriggerAudioMusicVolume::DefineSaveStruct(&fr, registry);
    s_dataClass = registry->AddTemplate(&fr);
}

// FUNCTION: 0x0079BD10
void __cdecl CCTriggerAudioVolume::RegisterSaveStruct(Gff4::RootedFile *registry)
{
    Gff4::Template buf(0x56415254);
    CCTriggerAudioVolume::DefineSaveStruct(&buf, registry);
    CCTriggerAudioVolume::s_dataClass = registry->AddTemplate(&buf);
}

// Folded with Stub::ReturnFour (0x00A11120).
// FUNCTION: 0x00A11120
int CCTriggerAudioVolume::GetTriggerKind()
{
    return 4;
}
