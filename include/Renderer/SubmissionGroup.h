#pragma once
#define protected public
#include <vector>
#undef protected
#include <string>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
void __cdecl _invalid_parameter_noinfo();
namespace Core { class VectorBase { public: void GetVectorRange(void***, void***); }; }
namespace ECBase { template<class T> class ECDynArray { public: void DeleteAll(bool); }; }
namespace Renderer { class ExclusionDirective; }
namespace std {
    template<> vector<void*>::vector(size_type);
    template<> vector<Renderer::ExclusionDirective*>::vector(size_type);
    template<> void vector<void*>::_Tidy() throw();
    template<> void vector<Renderer::ExclusionDirective*>::_Tidy() throw();
    template<> basic_string<wchar_t>::basic_string();
    template<> basic_string<wchar_t>::~basic_string();
}
namespace Renderer {
class SubmissionStage { public: int pad0[0x1f]; SubmissionStage(); ~SubmissionStage(); bool RemoveNode(void*); void ClearQueue(); void Submit(void*); };
class SubmissionClass { public: bool HasIncludes(); };
class ExclusionDirective { public: virtual void f00(int); virtual void f04(); virtual bool unk8(); virtual void f0C(ExclusionDirective*); virtual int GetId(); };
class SubmissionGroup : public Core::VectorBase {
public:
    SubmissionGroup(); ~SubmissionGroup();
    bool RemoveObject(void*); void ClearObjects(); void Render(void*); void* FindClass(const wchar_t*); bool HasIncludes(); void DeleteClasses(bool); void DeleteAll(); void MergeExclusion(ExclusionDirective*); SubmissionStage* AddClass(); void AddExclusion(ExclusionDirective*);
    std::vector<void*> unk0;
    std::vector<ExclusionDirective*> unk10;
    std::wstring name;
    bool unk3c;
    __forceinline int SizeOf() const { return unk0._Myfirst == 0 ? 0 : ((char*)unk0._Mylast - (char*)unk0._Myfirst) >> 2; }
};
}
