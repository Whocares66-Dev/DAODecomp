#pragma once
#define protected public
#include <vector>
#undef protected
#include "Renderer/SubmissionClass.h"
#include "ECBase/ECDynArray.h"
#include "Renderer/SubmissionStage.h"
#include <string>
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
namespace Renderer
{
class ExclusionDirective;
}
namespace std
{
template <> vector<void *>::vector(size_type);
template <> vector<Renderer::ExclusionDirective *>::vector(size_type);
template <> void vector<Renderer::ExclusionDirective *>::_Tidy() throw();
} // namespace std
namespace Renderer
{

class ExclusionDirective
{
  public:
    virtual void f00(int);
    virtual bool f04(void *);
    virtual bool unk8();
    virtual void f0C(ExclusionDirective *);
    virtual int GetId();
};
class SubmissionGroup : public ECBase::ECDynArray<void *>
{
  public:
    SubmissionGroup();
    ~SubmissionGroup();
    bool Classify(void *);
    bool RemoveObject(void *);
    void ClearObjects();
    void Render(void *);
    void *FindClass(const wchar_t *);
    bool HasIncludes();
    void DeleteClasses(bool);
    void DeleteAll();
    void MergeExclusion(ExclusionDirective *);
    SubmissionStage *AddClass();
    void AddExclusion(ExclusionDirective *);
    std::vector<ExclusionDirective *> unk10;
    std::wstring name;
    bool unk3c;
    __forceinline int SizeOf() const;
};
} // namespace Renderer
