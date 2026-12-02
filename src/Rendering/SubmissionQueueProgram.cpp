// The original translation unit of the object 0x0046C720..0x0046D170 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// The original translation unit of the object 0x0046C720..0x0046D170 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Renderer/SubmissionQueueProgram.h"
#include "Renderer/ADAlways.h"
#include <new>
#include "Renderer/ADClassAffinity.h"
#include "Renderer/ADNodeShadowCasterAffinity.h"
#include "Renderer/ADNodeInvisibleShadowCasterAffinity.h"
#include "Renderer/ADIncludesSemanticAffinity.h"
#include "Renderer/ADNoShadowCastAffinity.h"
#include "Renderer/ADSemanticNameAffinity.h"
#include "Renderer/ADMaterialNameAffinity.h"
#include "Renderer/ADAttributeAffinity.h"
#include "Renderer/ADMultiPassAffinity.h"

static __forceinline int SubmissionGroupCount(Renderer::SubmissionGroupList *l)
{
    return l->first == 0 ? 0 : l->last - l->first;
}

template <class T> __forceinline T *VectorData(std::vector<T> &v)
{
    if (!v.empty())
        return &v.front();
    return 0;
}

#include "Renderer/SQObject.h"

void __cdecl _invalid_parameter_noinfo();

struct SQObjectClassesAccess : std::vector<void *>
{
    using std::vector<void *>::_Myfirst;
    using std::vector<void *>::_Mylast;
};

#include "Renderer/SubmissionGroup.h"
#include "IRoomLayout.h"

template __declspec(noinline) __declspec(nothrow) void std::vector<Renderer::ExclusionDirective *>::_Tidy();

// These dependencies are private to the group's implementation. Publishing
// them conflicts with the queue program's matched string and array
// declarations.

namespace std
{
template <> void vector<void *>::_Tidy() throw();

template <> basic_string<wchar_t>::basic_string();

template <> basic_string<wchar_t>::~basic_string();

} // namespace std

__forceinline int Renderer::SubmissionGroup::SizeOf() const
{
    return _Myfirst == 0 ? 0 : ((char *)_Mylast - (char *)_Myfirst) >> 2;
}

int __cdecl _wcsicmp(const wchar_t *, const wchar_t *);

static __forceinline Renderer::ExclusionDirective **Data(std::vector<Renderer::ExclusionDirective *> &v)
{
    if (v.size() != 0)
        return &*v.begin();
    return 0;
}

// From src/Rendering/0x0046C720_Renderer_SubmissionQueueProgram_BumpVersion.cpp
// FUNCTION: 0x0046C720
void Renderer::SubmissionQueueProgram::BumpVersion()
{
    unsigned v = version;
    version = ((v + 1) & 0x7fff) | (v & 0xffff0000);
}

// From
// src/Rendering/0x0046C740_Renderer_SubmissionQueueProgram_SetActiveList.cpp
// FUNCTION: 0x0046C740
void Renderer::SubmissionQueueProgram::SetActiveList(unsigned which)
{
    unk3C = which;
    switch (which)
    {
    case 1:
        activeList = &groupsB;
        return;
    default:
        activeList = &groupsA;
        return;
    }
}

// From src/Rendering/0x0046C790_Renderer_SQObject_GetClasses.cpp
// FUNCTION: 0x0046C790
void Renderer::SQObject::GetClasses(unsigned int *count, void ***data)
{
    SQObjectClassesAccess &v = static_cast<SQObjectClassesAccess &>(classes);
    unsigned int n;
    if (v._Myfirst == 0)
        n = 0;
    else
        n = ((int)v._Mylast - (int)v._Myfirst) >> 2;
    *count = n;
    if (n > 0)
    {
        void **p = v._Myfirst;
        int d = 0;
        if (p != 0)
            d = ((int)v._Mylast - (int)p) >> 2;
        if (p == 0 || d == 0)
        {
            p = 0;
        }
        else
        {
            if (p > v._Mylast)
                _invalid_parameter_noinfo();
            if (p >= v._Mylast)
                _invalid_parameter_noinfo();
        }
        *data = p;
    }
}

// From src/Rendering/0x0046C7F0_Renderer_SubmissionQueueProgram_Clear.cpp
// FUNCTION: 0x0046C7F0
void Renderer::SubmissionQueueProgram::Clear()
{
    unsigned count = groupsA.size();
    SubmissionGroup **base = (SubmissionGroup **)VectorData(groupsA);
    unsigned i = 0;
    while (i < count)
    {
        base[i]->ClearObjects();
        ++i;
    }
    unk34 = 0;
}

// From
// src/Rendering/0x0046C870_Renderer_SubmissionQueueProgram_RemoveObject.cpp
// FUNCTION: 0x0046C870
void Renderer::SubmissionQueueProgram::RemoveObject(void *obj)
{
    SubmissionQueueProgram *self = this;
    unsigned count = SubmissionGroupCount((SubmissionGroupList *)activeList);
    SubmissionGroupList *list = (SubmissionGroupList *)activeList;
    SubmissionGroup **items = list->first;
    if (items != 0 && SubmissionGroupCount(list) != 0)
    {
        if (items > list->last)
            _invalid_parameter_noinfo();
        if (!(items < list->last))
            _invalid_parameter_noinfo();
    }
    else
    {
        items = 0;
    }
    for (unsigned i = 0; i < count; ++i)
    {
        if (items[i]->RemoveObject(obj))
        {
            --self->unk34;
            return;
        }
    }
}

// From src/Rendering/0x0046C900_Renderer_SubmissionQueueProgram_Remove.cpp
// FUNCTION: 0x0046C900
void Renderer::SubmissionQueueProgram::Remove(void *objects)
{
    Renderer::SubmissionQueueRange *range = (Renderer::SubmissionQueueRange *)objects;
    void **first = range->first;
    unsigned count;
    if (first == 0)
    {
        count = 0;
    }
    else
    {
        count = (unsigned)(range->last - first);
    }
    void **base;
    if (first == 0 || range->size() == 0)
    {
        base = 0;
    }
    else
    {
        void **last = range->last;
        if (first > last)
            _invalid_parameter_noinfo();
        if (first >= range->last)
            _invalid_parameter_noinfo();
        base = first;
    }
    for (unsigned i = 0; i < count; ++i)
    {
        RemoveObject(base[i]);
    }
}

// From
// src/Rendering/0x0046C970_Renderer_SubmissionQueueProgram_DeleteGroups.cpp
// FUNCTION: 0x0046C970
void Renderer::SubmissionQueueProgram::DeleteGroups(bool freeStorage)
{
    std::vector<void *> &v = *(std::vector<void *> *)this;
    unsigned int count = (unsigned int)v.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        Renderer::SubmissionGroup *g = (Renderer::SubmissionGroup *)v[i];
        if (g != 0)
        {
            g->~SubmissionGroup();
            operator delete(g);
        }
    }
    if (freeStorage)
    {
        v.clear();
        std::vector<void *>().swap(v);
    }
    else
    {
        v.resize(0, 0);
    }
}

// FUNCTION: 0x0046CA90
Renderer::SubmissionGroup::SubmissionGroup() : ECBase::ECDynArray<void *>(0), unk10(0)
{
    unk3c = true;
}

#pragma inline_depth(0)
#pragma inline_depth(255)

template <> inline void std::vector<void *>::_Tidy() throw()
{
    if (_Myfirst != 0)
    {
        _Destroy(_Myfirst, _Mylast);
        this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myfirst = 0, _Mylast = 0, _Myend = 0;
}

// From src/Rendering/0x0046CB00_Renderer_SubmissionQueueProgram_Classify.cpp
// FUNCTION: 0x0046CB00
void Renderer::SubmissionQueueProgram::Classify(void *obj)
{
    SQObject *o = (SQObject *)obj;
    ((ECBase::ECDynArray<unsigned> *)&o->classes)->Clear(false);
    unsigned count = activeList->size();
    SubmissionGroup **first = (SubmissionGroup **)VectorData(*activeList);
    for (unsigned i = 0; i < count; ++i)
    {
        if (first[i]->Classify(obj))
            break;
    }
    o->version = version;
}

// From src/Rendering/0x0046CBB0_Renderer_SubmissionQueueProgram_Submit.cpp
// FUNCTION: 0x0046CBB0
void Renderer::SubmissionQueueProgram::Submit(void *obj)
{
    SQObject *o = (SQObject *)obj;
    if (o->version != version)
        Classify(obj);
    unsigned int n = (unsigned int)o->classes.size();
    unsigned int count = n;
    void **data;
    o->GetClasses(&count, &data);
    for (unsigned int i = 0; i < count; ++i)
    {
        SubmissionQueueGroup *g = (SubmissionQueueGroup *)data[i];
        g->items.push_back((int)obj);
    }
    unk34++;
}

// From src/Rendering/0x0046CC80_Renderer_SubmissionQueueProgram_AddGroup.cpp
// FUNCTION: 0x0046CC80
Renderer::SubmissionGroup *Renderer::SubmissionQueueProgram::AddGroup()
{
    SubmissionGroup *g = new SubmissionGroup();
    groupsA.push_back((unsigned)g);
    SetActiveList(0);
    flags38 |= 1;
    return g;
}

// From src/Rendering/0x0046CD10_Renderer_SubmissionQueueProgram_Clear.cpp
// FUNCTION: 0x0046CD10
void Renderer::SubmissionQueueProgram::Clear(bool releaseStorage)
{
    reinterpret_cast<SubmissionQueueProgram *>(&groupsA)->DeleteGroups(releaseStorage);
    reinterpret_cast<Core::VectorHolder *>(&groupsB)->VectorClear<unsigned>(false);
    SetActiveList(0);
    unk34 = 0;
    BumpVersion();
}

// From
// src/Rendering/0x0046CD50_Renderer_SubmissionQueueProgram_RebuildFilteredPasses.cpp
// FUNCTION: 0x0046CD50
void Renderer::SubmissionQueueProgram::RebuildFilteredPasses()
{
    ((Core::VectorHolder *)&groupsB)->VectorClear<unsigned>(false);
    unsigned count = groupsA.size();
    unsigned *p = VectorData(groupsA);
    for (unsigned i = 0; i < count; ++i)
    {
        if (((SubmissionGroup *)p[i])->HasIncludes())
            groupsB.push_back(p[i]);
    }
}

// From
// src/Rendering/0x0046CDD0_Renderer_SubmissionQueueProgram_SubmissionQueueProgram.cpp
// FUNCTION: 0x0046CDD0
Renderer::SubmissionQueueProgram::~SubmissionQueueProgram()
{
    Clear(true);
}

// From src/Rendering/0x0046CE50_Renderer_SubmissionQueueProgram_Reset.cpp
// FUNCTION: 0x0046CE50
void Renderer::SubmissionQueueProgram::Reset()
{
    Clear(false);
}

// From src/Rendering/0x0046CE60_Renderer_SubmissionQueueProgram_MakeDefault.cpp
// FUNCTION: 0x0046CE60
void Renderer::SubmissionQueueProgram::MakeDefault()
{
    Clear(false);
    SubmissionGroup *group = AddGroup();
    SubmissionStage *stage = group->AddClass();
    void *directive = CreateAffinityDirective(0, (void *)0);
    stage->AddAffinityDirective((AffinityDirective *)directive);
}

// From src/Rendering/0x0046CE90_Renderer_SubmissionQueueProgram_LoadXml.cpp
// FUNCTION: 0x0046CE90
bool Renderer::SubmissionQueueProgram::LoadXml(const ECBase::ECString &name)
{
    bool ok = false;
    ECBase::ECString path = name + L".sub.xml";
    Resources res = Resources::Find(&path, DAT_00AF046C);
    if (res.resource != 0)
    {
        XMLParserBase *parser = XMLParser2::CreateXMLParser(res.Data(), res.Size());
        SQProgramBuilderXML2 *builder = new SQProgramBuilderXML2(parser, this);
        ok = parser->vf04();
        if (ok == 1)
            ok = builder->field40 == 0;
        XMLParser2::DestroyXMLParser(parser);
        if (builder)
            delete builder;
        if (ok == 1)
            goto done;
    }
    MakeDefault();
done:
    return ok;
}

// From
// src/Rendering/0x0046CFD0_Renderer_SubmissionQueueProgram_UpdateFilteredPasses.cpp
// FUNCTION: 0x0046CFD0
void Renderer::SubmissionQueueProgram::UpdateFilteredPasses()
{
    if (flags38 & 1)
    {
        RebuildFilteredPasses();
        SetActiveList(1);
        flags38 &= 0xfffffffe;
    }
}

// From
// src/Rendering/0x0046CFF0_Renderer_SubmissionQueueProgram_SubmissionQueueProgram.cpp
// FUNCTION: 0x0046CFF0
Renderer::SubmissionQueueProgram::SubmissionQueueProgram()
    : SubmissionQueue(1), groupsA(0), unk34(0), flags38(0), unk3C(0), groupsB(0)
{
    version = s_nextSerial << 16;
    s_nextSerial = (s_nextSerial + 1) & 0xffff;
    SetActiveList(0);
    MakeDefault();
}

// From src/Rendering/0x0046D0C0_Renderer_SubmissionQueueProgram_Render.cpp
// FUNCTION: 0x0046D0C0
void Renderer::SubmissionQueueProgram::Render(void *items)
{
    unsigned n = groupsA.size();
    SubmissionGroup **base = (SubmissionGroup **)VectorData(groupsA);
    for (unsigned i = 0; i < n; ++i)
        base[i]->Render(items);
    UpdateFilteredPasses();
}

// From src/Rendering/0x0046D140_Renderer_SubmissionQueueProgram_Load.cpp
// FUNCTION: 0x0046D140
bool Renderer::SubmissionQueueProgram::Load(void *name, bool clearFirst)
{
    if (clearFirst)
    {
        Clear(true);
    }
    return LoadXml(*(ECBase::ECString *)name);
}

namespace Renderer
{
inline ADMultiPassAffinity::ADMultiPassAffinity()
{
}

__forceinline void InitializeAffinity(ADClassAffinity *p, int a, int b)
{
    new (p) ADClassAffinity;
    p->unk8 = b;
    p->unkC = a;
}

__forceinline void InitializeAffinity(ADAttributeAffinity *p, int a)
{
    new (p) ADAttributeAffinity;
    p->unk4 = a;
}

__forceinline void InitializeAffinity(ADMultiPassAffinity *p, unsigned char b)
{
    new (p) ADMultiPassAffinity;
    p->unk4 = b;
}
} // namespace Renderer
