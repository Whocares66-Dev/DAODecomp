// The original translation unit of the object 0x0046E9F0..0x0046F080 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Renderer/ADAttributeAffinity.h"
#include "Graphics/IRenderableNode.h"
#include "Renderer/SubmissionGroup.h"
#include "Renderer/SQObject.h"
#include "IRoomLayout.h"

// These dependencies are private to the group's implementation. Publishing
// them conflicts with the queue program's matched string and array
// declarations.

namespace std
{
template <> basic_string<wchar_t>::~basic_string();

}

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

// From src/Rendering/0x0046E9F0_Renderer_ADAttributeAffinity_Matches.cpp
// FUNCTION: 0x0046E9F0
bool Renderer::ADAttributeAffinity::Matches(void *node)
{
    return (attributeMask & ((Graphics::IRenderableNode *)node)->flags) ? true : false;
}

Renderer::ADAttributeAffinity *CreateADAttributeAffinityForVerification()
{
    return new Renderer::ADAttributeAffinity;
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
int Renderer::ADAttributeAffinity::GetKind()
{
    return 2;
}

int Renderer::IAffinityDirective::GetKind()
{
    return 10;
}

// FUNCTION: 0x0046EA00
bool Renderer::SubmissionGroup::RemoveObject(void *obj)
{
    void **begin;
    void **end;
    GetRange(&begin, &end);
    void **it = begin;
    void **last = end;
    while (it != last)
    {
        SubmissionStage *s = reinterpret_cast<SubmissionStage *>(*it);
        s->RemoveNode(obj);
        ++it;
    }
    return false;
}

// FUNCTION: 0x0046EA40
void Renderer::SubmissionGroup::ClearObjects()
{
    Renderer::SubmissionStage **first = (Renderer::SubmissionStage **)_Myfirst;
    Renderer::SubmissionStage **last = (Renderer::SubmissionStage **)_Mylast;
    Renderer::SubmissionStage **begin = first;
    int count = SizeOf();
    Renderer::SubmissionStage **base;
    if (begin != 0 && SizeOf() != 0)
    {
        if (begin > (Renderer::SubmissionStage **)_Mylast)
        {
            _invalid_parameter_noinfo();
        }
        if (begin >= (Renderer::SubmissionStage **)_Mylast)
        {
            _invalid_parameter_noinfo();
        }
        base = begin;
    }
    else
    {
        base = 0;
    }
    for (unsigned i = 0; i < (unsigned)count; ++i)
    {
        base[i]->ClearQueue();
    }
}

// FUNCTION: 0x0046EAA0
void Renderer::SubmissionGroup::Render(void *ctx)
{
    if (!unk3c)
        return;
    unsigned count = this->size();
    SubmissionStage **begin;
    if (!this->empty())
        begin = (SubmissionStage **)&*this->begin();
    else
        begin = 0;
    for (unsigned i = 0; i < count; ++i)
        begin[i]->Submit(ctx);
}

// FUNCTION: 0x0046EB10
void *Renderer::SubmissionGroup::FindClass(const wchar_t *name)
{
    unsigned count = this->size();
    void **__restrict base;
    if (!this->empty())
        base = &this->front();
    else
        base = 0;
    for (unsigned i = 0; i < count; ++i)
    {
        IRoomLayout *layout = (IRoomLayout *)base[i];
        if (_wcsicmp(name, ((std::wstring *)layout->IRoomLayout::GetName())->c_str()) == 0)
            return base[i];
    }
    return 0;
}

// FUNCTION: 0x0046EBA0
bool Renderer::SubmissionGroup::HasIncludes()
{
    unsigned count = this->size();
    SubmissionClass **begin;
    if (this->size() != 0)
    {
        void **p = _Myfirst;
        if (p > _Mylast)
            _invalid_parameter_noinfo();
        if (p >= _Mylast)
            _invalid_parameter_noinfo();
        begin = (SubmissionClass **)p;
    }
    else
        begin = 0;
    for (unsigned i = 0; i < count; ++i)
    {
        if (begin[i]->HasIncludes())
            return true;
    }
    return false;
}

template <> inline void std::vector<void *>::_Tidy() throw()
{
    if (_Myfirst != 0)
    {
        _Destroy(_Myfirst, _Mylast);
        this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myfirst = 0, _Mylast = 0, _Myend = 0;
}

// FUNCTION: 0x0046EC10
void Renderer::SubmissionGroup::DeleteClasses(bool freeStorage)
{
    unsigned int count = (unsigned int)this->size();
    for (unsigned int i = 0; i < count; ++i)
    {
        Renderer::SubmissionStage *s = (Renderer::SubmissionStage *)static_cast<std::vector<void *> &>(*this)[i];
        if (s != 0)
        {
            s->~SubmissionStage();
            operator delete(s);
        }
    }
    if (freeStorage)
    {
        this->clear();
        std::vector<void *>().swap(*this);
    }
    else
    {
        this->resize(0, 0);
    }
}

// FUNCTION: 0x0046ED30
void Renderer::SubmissionGroup::DeleteAll()
{
    DeleteClasses(true);
    ((ECBase::ECDynArray<void *> *)&unk10)->DeleteAll(true);
}

// FUNCTION: 0x0046ED50
void Renderer::SubmissionGroup::MergeExclusion(ExclusionDirective *directive)
{
    int key = directive->GetId();
    size_t n = unk10.size();
    ExclusionDirective **p = Data(unk10);
    for (size_t i = 0; i < n; ++i)
    {
        if (p[i]->GetId() == key)
        {
            p[i]->f0C(directive);
            directive->f00(1);
            return;
        }
    }
    unk10.push_back(directive);
}

// FUNCTION: 0x0046EE50
Renderer::SubmissionStage *Renderer::SubmissionGroup::AddClass()
{
    SubmissionStage *s = new SubmissionStage();
    this->push_back(s);
    return s;
}

#pragma inline_depth(0)

// FUNCTION: 0x0046EED0
Renderer::SubmissionGroup::~SubmissionGroup()
{
    DeleteAll();
}

#pragma inline_depth(255)

// From src/Rendering/0x0046EF40_Renderer_SubmissionGroup_Classify.cpp
// FUNCTION: 0x0046EF40
bool Renderer::SubmissionGroup::Classify(void *node)
{
    ExclusionDirective **begin;
    ExclusionDirective **end;
    ((ECBase::ECDynArray<ExclusionDirective *> *)&unk10)->GetRange(&begin, &end);
    SQObject *item = reinterpret_cast<SQObject *>(node);
    for (ExclusionDirective **it = begin; it != end; ++it)
    {
        if ((*it)->f04(item) == true)
        {
            return false;
        }
    }
    void **stageBegin;
    void **stageEnd;
    GetRange(&stageBegin, &stageEnd);
    for (; stageBegin != stageEnd; ++stageBegin)
    {
        SubmissionStage *stage = reinterpret_cast<SubmissionStage *>(*stageBegin);
        if (stage->AcceptsNode(item))
        {
            item->classes.push_back(stage);
            if (!reinterpret_cast<SubmissionClass *>(stage)->KeepsCopy())
            {
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: 0x0046F040
void Renderer::SubmissionGroup::AddExclusion(ExclusionDirective *directive)
{
    ExclusionDirective *copy = directive;
    if (copy != 0)
    {
        _ReadWriteBarrier();
        ExclusionDirective *d = copy;
        if (d->IsMergeable())
        {
            MergeExclusion(d);
            return;
        }
        unk10.push_back(directive);
    }
}
