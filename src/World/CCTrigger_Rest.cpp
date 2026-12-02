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

// the exe calls these out of line
template <> std::basic_string<wchar_t>::basic_string();
template <> std::basic_string<wchar_t>::~basic_string();
template <> void std::vector<void *>::_Tidy() throw();

namespace SaveSchema
{
void __cdecl AddObjectEventScriptField(void *builder, void *arg);
void __cdecl AddCommandListAndActionQueueFields(Gff4::Template *builder, void *arg);
} // namespace SaveSchema

extern const unsigned char DAT_00B593FE;

// The default arguments are distinct temporaries with their own lifetimes (Load
// 0x0079A1D0).
class TriggerDefaultString : public ECBase::ECString
{
  public:
    TriggerDefaultString(const wchar_t *s) : ECBase::ECString(s)
    {
    }
};

class TriggerDefaultResRef : public CResRef
{
  public:
    TriggerDefaultResRef(char *s) : CResRef(s)
    {
    }
};

// By-value construction preserves the temporary and its cleanup at the
// assignment.
static __forceinline void AssignTemplateName(ECBase::ECString &destination, ECBase::ECString name)
{
    destination = name;
}

// FUNCTION: 0x0067A690
void *CCTrigger::Create(int type)
{
    switch (type)
    {
    case 0:
        return new CCTrigger();
    case 2:
        return new CCTriggerTrap();
    case 1:
        return new CCTriggerAreaTransition();
    case 3:
        return new CCTriggerAudioReverb();
    case 4:
        return new CCTriggerAudioVolume();
    case 5:
        return new CCTriggerAudioMusicVolume();
    default:
        return new CCTrigger();
    }
}

static __forceinline float TriggerDotXYZ(const Math::Vector4f &a, const Math::Vector4f &b)
{
    return a.y * b.y + b.x * a.x + a.z * b.z;
}

static __forceinline Math::Vector4f TriggerSubtract(const Math::Vector4f &a, const Math::Vector4f &b)
{
    Math::Vector4f d;
    d.v = _mm_sub_ps(a.v, b.v);
    return d;
}

static __forceinline Math::Vector4f TriggerScale(const Math::Vector4f &v, float t)
{
    return Math::Vector4f(t * v.x, t * v.y, t * v.z);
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
int CCTrigger::GetDataClass()
{
    return s_saveTemplate;
}

// FUNCTION: 0x0079B0B0
CCTrigger::CCTrigger()
    : CCObject(DAT_00B593FE, -1), linkedToFlags(0), autoRemoveKey(0), trapOneShot(1), cursor(0), highlightHeight(0.1f),
      pointCount(0), points(0), outlineCount(0), outlineIndices(0), pad49C(0), creatorId(-1), unk4A4(-1), unk4A8(-1),
      unk4AC(0), unk4B0(0), minX(0.0f), maxX(0.0f), minY(0.0f), maxY(0.0f), unk4D0(0)
{
    cachedQueryX = 0.0f;
    cachedQueryY = 0.0f;
    cachedQueryZ = 0.0f;
    cachedNearestX = 0.0f;
    cachedNearestY = 0.0f;
    cachedNearestZ = 0.0f;
    *(volatile int *)&spawnHandled = 0;
    g_clientExoApp->aiMaster->SetAILevel(this, 0);
}

// FUNCTION: 0x0079B6B0
void CCTrigger::SetLocation(CCArea *area, void *position, int flag)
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
                                                            (int)this->CGameObject_data.Get(), 10, (int)ev);
            }
        }
        this->spawnHandled = 1;
        CCObject::SetLocation(area, position, flag);
    }
}

// FUNCTION: 0x0079B840
void CCTrigger::DefineSaveStruct(void *templ, void *registry)
{
    CCObject::SaveSchema_IdTagPosition(templ, (int)registry);
    CCObject::SaveSchema_Orientation(templ, (int)registry);
    CCObject::SaveSchema_TemplateResRef(templ, (int)registry);
    CCObject::SaveSchema_Active(templ, (int)registry);
    SaveSchema::AddObjectEventScriptField(templ, registry);
    SaveSchema::AddCommandListAndActionQueueFields((Gff4::Template *)templ, registry);
    CCObject::SaveSchema_ScriptVarTable(templ, (int)registry);
    typedef void (Gff4::Template::*FieldMethod)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*SaveFieldMethod)(unsigned int, Gff4::FieldType);
    SaveFieldMethod addField = reinterpret_cast<SaveFieldMethod>(static_cast<FieldMethod>(&Gff4::Template::AddField));
    (((Gff4::Template *)templ)->*addField)(0x3ef0, Gff4::FieldType(5));
    (((Gff4::Template *)templ)->*addField)(0x3ee5, Gff4::FieldType(0x8000000a));
}

// FUNCTION: 0x0079BA40
void CCTrigger::RegisterSaveStruct(void *registry)
{
    Gff4::Template b(0x52475254);
    DefineSaveStruct(&b, registry);
    s_saveTemplate = ((Gff4::RootedFile *)registry)->AddTemplate(&b);
}

static __forceinline void SetTriggerTag(CCTrigger *trigger, const ECBase::ECString &tag)
{
    trigger->SetTag(const_cast<ECBase::ECString *>(&tag));
}
