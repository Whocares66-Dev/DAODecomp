#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FrameBufferFilter.h"
#include "Renderer/FBIDumpRenderTarget.h"
#include "Renderer/FBEffectBuilderXML2.h"
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FBIRunSemantic.h"
#include "Renderer/FrameBufferStage.h"
#include "Renderer/SubmissionQueueProgram.h"
#include <wchar.h>

extern unsigned int g_graphicsDetailLevel;
extern void *g_pendingFBBind;

typedef WStringMap<Renderer::FrameBufferResource *>::Map ResourceMap;
typedef ResourceMap::_Mybase ResourceTree;

template <> ResourceTree::iterator ResourceTree::find(const key_type &);
template <> Renderer::FrameBufferResource *&ResourceMap::operator[](const key_type &);
template <> void ResourceTree::_Erase(_Nodeptr);

template <> ECBase::ECDynArray<Renderer::FrameBufferStage *>::ECDynArray(unsigned int);
template <> ECBase::ECDynArray<Renderer::FrameBufferEffect *>::ECDynArray(unsigned int);

template <> inline __declspec(noinline) ECBase::ECDynArray<Renderer::FrameBufferStage *>::~ECDynArray()
{
}
template <> inline __declspec(noinline) ECBase::ECDynArray<Renderer::FrameBufferEffect *>::~ECDynArray()
{
}
template <> void std::vector<Renderer::FrameBufferStage *>::push_back(Renderer::FrameBufferStage *const &);
template <> Renderer::FrameBufferStage **ECBase::ECDynArray<Renderer::FrameBufferStage *>::DataOrNull();

static __forceinline Renderer::FrameBufferResource *FindResourceByName(Renderer::FrameBufferEffect *effect,
                                                                       const ECBase::ECString &name)
{
    return effect->FindResource(&name);
}

// FUNCTION: 0x00455910
Renderer::FrameBufferEffect *Renderer::FrameBufferEffect::Create(const wchar_t *name)
{
    return new FrameBufferEffect(name);
}

// FUNCTION: 0x0045F1D0
int Renderer::FrameBufferEffect::LoadEffectFile(const ECBase::ECString &name,
                                                ECBase::ECDynArray<FrameBufferEffect *> &effects)
{
    Renderer::FBEffectBuilderXML2 *builder = 0;
    int before = effects.size();
    ECBase::ECString path = name + L".ffx.xml";
    Resources res = Resources::Find(path, DAT_00AF046C);
    if (res.resource != 0)
    {
        XMLParserBase *parser = XMLParser2::CreateXMLParser(res.Data(), res.Size());
        builder = new Renderer::FBEffectBuilderXML2(parser, &effects);
        parser->vf04();
        XMLParser2::DestroyXMLParser(parser);
        delete builder;
    }
    int after = effects.size();
    return after - before;
}

// FUNCTION: 0x0045F310
void Renderer::FrameBufferEffect::EnableDependencies()
{
    unsigned int count = requirements.size();
    for (unsigned i = 0; i < count; ++i)
    {
        FrameBufferEffect *effect = requirements[i];
        if (!effect->enabled)
        {
            effect->SetEnabled(true);
            effect->UpdateDependencies(1);
        }
    }
}

// FUNCTION: 0x0045F4E0
int Renderer::FrameBufferEffect::GetStageCount() const
{
    FrameBufferStage **first = stages.RawFirst();
    if (first == 0)
    {
        return 0;
    }
    return static_cast<int>(stages.RawLast() - first);
}

// FUNCTION: 0x0045F500
Renderer::FrameBufferStage *Renderer::FrameBufferEffect::GetStage(unsigned int index)
{
    if (index < stages.size())
    {
        return (*stages.GetOrDefault(index));
    }
    return 0;
}

// FUNCTION: 0x0045F610
void Renderer::FrameBufferEffect::RemoveDependent(FrameBufferEffect *effect)
{
    ECBase::ECDynArray<FrameBufferEffect *> *d = &dependents;
    unsigned int index = 0;
    unsigned int count = d->size();
    bool removed = false;
    do
    {
        if ((unsigned int)index >= (unsigned int)count)
        {
            return;
        }
        if ((*d)[index] == effect)
        {
            removed = true;
            d->RemoveAt(index);
        }
        index = index + 1;
    } while (!removed);
}

// FUNCTION: 0x0045F680
void Renderer::FrameBufferEffect::DetachFromRequirements()
{
    unsigned count = requirements.size();

    for (unsigned i = 0; i < count;)
    {
        requirements[i]->RemoveDependent(this);
        if (i + 1 < count)
        {
            ++i;
            continue;
        }
        break;
    }
}

// FUNCTION: 0x0045F770
void Renderer::FrameBufferEffect::BroadcastEvent(int event)
{
    WStringMap<FrameBufferResource *>::Iterator i;
    for (resources.Begin(i); i.valid; resources.Next(i))
    {
        resources.Value(i)->OnEvent(event);
    }
}

// FUNCTION: 0x0045F820
void Renderer::FrameBufferEffect::Refresh()
{
    for (unsigned int i = 0; i < stages.size(); ++i)
    {
        FrameBufferStage **p =
            (i < stages.size()) ? stages.RawFirst() + i : &ECBase::ECDynArray<FrameBufferStage *>::s_default;
        (*p)->Refresh();
    }
}

// FUNCTION: 0x0045F870
void Renderer::FrameBufferEffect::UpdateDependencies(unsigned int flags)
{
    if (flags & 1)
    {
        EnableDependencies();
    }
    if (flags & 2)
    {
        ReleaseRequirements();
    }
    if (flags & 4)
    {
        DetachFromRequirements();
    }
}

// FUNCTION: 0x0045FA10
void Renderer::FrameBufferEffect::SetEnabled(bool enabled)
{
    unsigned char old = this->enabled;
    this->enabled = enabled;
    if (!enabled)
    {
        if (old)
        {
            Run(1);
            UpdateDependencies(2);
        }
    }
    else
    {
        if (!old)
        {
            Run(0);
            UpdateDependencies(1);
        }
    }
}

// FUNCTION: 0x0045FA60
Renderer::FrameBufferStage *Renderer::FrameBufferEffect::FindStage(const ECBase::ECString &name)
{
    unsigned count = stages.size();
    FrameBufferStage **base = stages.Begin();
    for (unsigned i = 0; i < count; ++i)
    {
        ECBase::ECString *stageName = &base[i]->name;
        if (*stageName == name)
            return base[i];
    }
    return 0;
}

// FUNCTION: 0x0045FAE0
void Renderer::FrameBufferEffect::ReleaseRequirements()
{
    unsigned count = requirements.size();
    for (unsigned i = 0; i < count; ++i)
    {
        FrameBufferEffect *req = (*requirements.GetOrDefault(i));
        unsigned dcount = req->dependents.size();
        unsigned j = 0;
        unsigned char any = 0;
        do
        {
            if (j < dcount)
            {
                FrameBufferEffect *d = (*req->dependents.GetOrDefault(j));
                if (d != this)
                    any |= d->enabled;
                ++j;
            }
            else
            {
                break;
            }
        } while (!any);
        if (!any)
        {
            req->SetEnabled(false);
            req->UpdateDependencies(2);
        }
    }
}

// FUNCTION: 0x0045FD50
template <> void WStringMap<Renderer::FrameBufferResource *>::ClearAndDeleteValues()
{
    for (Map::iterator it = map.begin(); it != map.end(); ++it)
    {
        delete it->second;
    }
    map.clear();
}

// FUNCTION: 0x004600B0
void Renderer::FrameBufferEffect::Run(int event)
{
    if (enabled != 0 && minLod <= (int)g_graphicsDetailLevel)
    {
        BroadcastEvent(event);
        ECBase::ECDynArray<FrameBufferStage *> *v = &stages;
        FrameBufferStage **items = v->DataOrNull();
        FrameBufferStage **first = v->RawFirst();
        int count;
        if (first == 0)
        {
            count = 0;
        }
        else
        {
            count = ((int)v->RawLast() - (int)first) >> 2;
        }
        for (int i = 0; i < count; ++i)
        {
            items[i]->Run(event);
        }
    }
}

// FUNCTION: 0x00460280
void Renderer::FrameBufferEffect::AddResource(FrameBufferResource *resource)
{
    const ECBase::ECString &key = resource->name;
    ResourceMap::iterator end = resources.map.end();
    if (resources.map.find(key) == end)
    {
        resources.Insert(key, resource);
    }
}

// FUNCTION: 0x004602D0
Renderer::FrameBufferResource *Renderer::FrameBufferEffect::FindResource(const ECBase::ECString *name)
{
    ResourceMap::iterator end = resources.map.end();
    if (resources.map.find(*name) != end)
    {
        return resources.map[*name];
    }
    return 0;
}

// FUNCTION: 0x00460370
void Renderer::FrameBufferEffect::AddStage(FrameBufferStage *stage)
{
    if (stage != 0)
    {
        stages.push_back(stage);
    }
}

// FUNCTION: 0x004610A0
bool Renderer::FrameBufferEffect::ParseRunInstruction(FrameBufferFilter *filter, FrameBufferEffect *) throw()
{
    FBIRunSemantic *instruction;
    wchar_t *token = wcstok(0, L" \t");
    if (token == 0 || _wcsicmp(token, L"preferred") == 0)
    {
        void *target = filter->FindSemantic(0);
        if (target == 0)
        {
            return false;
        }
        instruction = new FBIRunSemantic(filter, target, g_pendingFBBind);
    }
    else
    {
        if (_wcsicmp(token, L"semantic") != 0)
        {
            return false;
        }
        wchar_t *name = wcstok(0, L" \t");
        if (name == 0)
        {
            return false;
        }
        void *target = filter->FindSemantic(name);
        if (target == 0)
        {
            return false;
        }
        instruction = new FBIRunSemantic(filter, target, g_pendingFBBind);
    }
    g_pendingFBBind = 0;
    if (instruction != 0)
    {
        if (instruction->enabled != 0)
        {
            filter->AddInstruction(instruction);
            return true;
        }
        delete instruction;
    }
    return false;
}

namespace Renderer
{
bool __cdecl FBParseDump(FrameBufferFilter *filter, FrameBufferEffect *effect);
}

// FUNCTION: 0x00461190
bool __cdecl Renderer::FBParseDump(FrameBufferFilter *filter, FrameBufferEffect *effect)
{
    wchar_t *tok = wcstok(0, L" \t");
    if (tok == 0)
    {
        return false;
    }
    ECBase::ECString name(tok);
    FrameBufferResource *target = effect->FindResource(&name);
    tok = wcstok(0, L" \t");
    ECBase::ECString path;
    if (tok == 0)
    {
        path = target->name + ".dds";
    }
    else
    {
        path.Assign(tok);
    }
    if (target->kind == 0)
    {
        FBIDumpRenderTarget *inst = new FBIDumpRenderTarget(target, &path);
        if (inst != 0)
        {
            if (inst->enabled != 0)
            {
                filter->AddInstruction(inst);
                return true;
            }
            delete inst;
        }
    }
    return false;
}

// FUNCTION: 0x00461400
Renderer::FrameBufferEffect::FrameBufferEffect(const wchar_t *name)
    : enabled(0), stages(0), resources(0), dependents(0), requirements(0)
{
    layer = 0;
    minLod = 0;
    availability88 = 0;
    this->name.Assign(name);
}

// FUNCTION: 0x004614B0
Renderer::FrameBufferEffect::~FrameBufferEffect()
{
    UpdateDependencies(6);
    stages.DeleteAll(true);
    resources.ClearAndDeleteValues();
}

// The executable labels this raw array accessor std::vector<?>::begin.
namespace Renderer
{
bool __cdecl FBParseAssignment(wchar_t *name, FrameBufferFilter *filter, FrameBufferEffect *effect);
bool __cdecl FBParseCopy(FrameBufferFilter *filter, FrameBufferEffect *effect);
bool __cdecl FBParseBind(FrameBufferFilter *filter, FrameBufferEffect *effect);
bool __cdecl FBParseFilterLine(FrameBufferEffect *effect, FrameBufferFilter *filter, wchar_t *line);
} // namespace Renderer

// FUNCTION: 0x00461570
bool __cdecl Renderer::FBParseFilterLine(FrameBufferEffect *effect, FrameBufferFilter *filter, wchar_t *line)
{
    static const wchar_t *s_filterLineSeparators = L" \t";
    wchar_t *token = wcstok(line, s_filterLineSeparators);
    if (token != 0)
    {
        if (_wcsicmp(token, L"copy") == 0)
        {
            return FBParseCopy(filter, effect);
        }
        if (_wcsicmp(token, L"bind") == 0)
        {
            return FBParseBind(filter, effect);
        }
        if (_wcsicmp(token, L"run") == 0)
        {
            return FrameBufferEffect::ParseRunInstruction(filter, effect);
        }
        if (_wcsicmp(token, L"dump") == 0)
        {
            return FBParseDump(filter, effect);
        }
        return FBParseAssignment(token, filter, effect);
    }
    return false;
}

// FUNCTION: 0x005C91F0
template <> Renderer::FrameBufferStage **ECBase::ECDynArray<Renderer::FrameBufferStage *>::DataOrNull()
{
    return Begin();
}

// FUNCTION: 0x0067A1D0
void __thiscall Renderer::FrameBufferEffect::SetFloatParameter(CCArea *, FrameBufferEffect *effect, const wchar_t *name,
                                                               float value)
{
    FrameBufferResource *resource = FindResourceByName(effect, name);
    if (resource != 0 && resource->kind == 3)
    {
        static_cast<FBFloat32Resource *>(resource)->SetValue(value);
    }
}

#include "Renderer/FrameBufferResource.h"
typedef WStringMap<Renderer::FrameBufferResource *> RMap;
// Begin with the empty case first (the branch order here: jne to the begin()
// path).
static __forceinline void BeginE(RMap &m, RMap::Iterator &it)
{
    if (m.map.empty())
        it.valid = false;
    else
    {
        it.it = m.map.begin();
        it.valid = true;
    }
}
// From src/Rendering/0x0045F8A0_Renderer_FrameBufferEffect_BlendFrom.cpp
// FUNCTION: 0x0045F8A0
void Renderer::FrameBufferEffect::BlendFrom(void *otherPtr, float duration)
{
    FrameBufferEffect *other = (FrameBufferEffect *)otherPtr;
    if (other && other->name == name)
    {
        RMap::Iterator i, j;
        RMap &b = other->resources;
        BeginE(resources, i);
        BeginE(b, j);
        while (i.valid)
        {
            resources.Value(i)->BlendFrom(b.Value(j), duration);
            resources.Next(i);
            b.Next(j);
        }
    }
}
