#include "../../include/Renderer/SubmissionGroup.h"
// These dependencies are private to the group's implementation. Publishing
// them conflicts with the queue program's matched string and array declarations.
namespace ECBase { template<class T> class ECDynArray { public: void DeleteAll(bool); }; }
namespace std {
    template<> void vector<void*>::_Tidy() throw();
    template<> basic_string<wchar_t>::basic_string();
    template<> basic_string<wchar_t>::~basic_string();
}
__forceinline int Renderer::SubmissionGroup::SizeOf() const
{
    return unk0._Myfirst == 0 ? 0 : ((char*)unk0._Mylast - (char*)unk0._Myfirst) >> 2;
}
class IRoomLayout { public: std::wstring& GetName(); };
int __cdecl _wcsicmp(const wchar_t*, const wchar_t*);
static __forceinline Renderer::ExclusionDirective** Data(std::vector<Renderer::ExclusionDirective*>& v) { if (v.size() != 0) return &*v.begin(); return 0; }
// FUNCTION: 0x0046CA90
Renderer::SubmissionGroup::SubmissionGroup() : unk0(0), unk10(0)
{
    unk3c = true;
}

// FUNCTION: 0x0046EA00
bool Renderer::SubmissionGroup::RemoveObject(void* obj)
{
    void** begin;
    void** end;
    GetVectorRange(&begin, &end);
    void** it = begin;
    void** last = end;
    while (it != last) {
        SubmissionStage* s = reinterpret_cast<SubmissionStage*>(*it);
        s->RemoveNode(obj);
        ++it;
    }
    return false;
}

// FUNCTION: 0x0046EA40
void Renderer::SubmissionGroup::ClearObjects()
{
    Renderer::SubmissionStage** first = (Renderer::SubmissionStage**)unk0._Myfirst;
    Renderer::SubmissionStage** last = (Renderer::SubmissionStage**)unk0._Mylast;
    Renderer::SubmissionStage** begin = first;
    int count = SizeOf();
    Renderer::SubmissionStage** base;
    if (begin != 0 && SizeOf() != 0) {
        if (begin > (Renderer::SubmissionStage**)unk0._Mylast) {
            _invalid_parameter_noinfo();
        }
        if (begin >= (Renderer::SubmissionStage**)unk0._Mylast) {
            _invalid_parameter_noinfo();
        }
        base = begin;
    } else {
        base = 0;
    }
    for (unsigned i = 0; i < (unsigned)count; ++i) {
        base[i]->ClearQueue();
    }
}

// FUNCTION: 0x0046EAA0
void Renderer::SubmissionGroup::Render(void* ctx) {
 if (!unk3c) return;
 unsigned count = unk0.size();
 SubmissionStage** begin;
 if (!unk0.empty()) begin = (SubmissionStage**)&*unk0.begin(); else begin = 0;
 for (unsigned i = 0; i < count; ++i) begin[i]->Submit(ctx);
}



// FUNCTION: 0x0046EB10
void* Renderer::SubmissionGroup::FindClass(const wchar_t* name)
{
    unsigned count = unk0.size();
    void** __restrict base; if (!unk0.empty()) base = &unk0.front(); else base = 0;
    for (unsigned i = 0; i < count; ++i) {
        IRoomLayout* layout = (IRoomLayout*)base[i];
        if (_wcsicmp(name, layout->GetName().c_str()) == 0) return base[i];
    }
    return 0;
}



// FUNCTION: 0x0046EBA0
bool Renderer::SubmissionGroup::HasIncludes()
{
    unsigned count = unk0.size();
    SubmissionClass** begin;
    if (unk0.size() != 0) {
        void** p = unk0._Myfirst;
        if (p > unk0._Mylast) _invalid_parameter_noinfo();
        if (p >= unk0._Mylast) _invalid_parameter_noinfo();
        begin = (SubmissionClass**)p;
    } else begin = 0;
    for (unsigned i=0; i<count; ++i) {
        if (begin[i]->HasIncludes()) return true;
    }
    return false;
}

// FUNCTION: 0x0046ED30
void Renderer::SubmissionGroup::DeleteAll()
{
    DeleteClasses(true);
    ((ECBase::ECDynArray<void*>*)&unk10)->DeleteAll(true);
}

// FUNCTION: 0x0046ED50
void Renderer::SubmissionGroup::MergeExclusion(ExclusionDirective* directive)
{
    int key = directive->GetId();
    size_t n = unk10.size();
    ExclusionDirective** p = Data(unk10);
    for (size_t i = 0; i < n; ++i) {
        if (p[i]->GetId() == key) {
            p[i]->f0C(directive);
            directive->f00(1);
            return;
        }
    }
    unk10.push_back(directive);
}

// FUNCTION: 0x0046EE50
Renderer::SubmissionStage* Renderer::SubmissionGroup::AddClass()
{
    SubmissionStage* s = new SubmissionStage();
    unk0.push_back(s);
    return s;
}

#pragma inline_depth(0)
// FUNCTION: 0x0046EED0
Renderer::SubmissionGroup::~SubmissionGroup()
{
    DeleteAll();
}

#pragma inline_depth(255)
// FUNCTION: 0x0046F040
void Renderer::SubmissionGroup::AddExclusion(ExclusionDirective* directive)
{
    ExclusionDirective* copy = directive;
    if (copy != 0) {
        _ReadWriteBarrier();
        ExclusionDirective* d = copy;
        if (d->unk8()) {
            MergeExclusion(d);
            return;
        }
        unk10.push_back(directive);
    }
}

namespace std {
    template<> inline void vector<void*>::_Tidy() throw() {
        if (_Myfirst != 0) {
            _Destroy(_Myfirst, _Mylast);
            this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
        }
        _Myfirst = 0, _Mylast = 0, _Myend = 0;
    }
}

// FUNCTION: 0x0046EC10
void Renderer::SubmissionGroup::DeleteClasses(bool freeStorage)
{
    unsigned int count = (unsigned int)unk0.size();
    for (unsigned int i = 0; i < count; ++i) {
        Renderer::SubmissionStage* s = (Renderer::SubmissionStage*)unk0[i];
        if (s != 0) {
            s->~SubmissionStage();
            operator delete(s);
        }
    }
    if (freeStorage) {
        unk0.clear();
        std::vector<void*>().swap(unk0);
    } else {
        unk0.resize(0, 0);
    }
}

