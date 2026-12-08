#pragma once
#include "ECBase/ECString.h"
#include <vector>
#include "Renderer/SubmissionClass.h"
#include "ECBase/ECDynArray.h"
#include "Renderer/SubmissionStage.h"
#include <string>
#include "dao_vc8_intrin.h"
namespace Graphics { class IRenderableNode; }
namespace Renderer { class RenderContext; }
namespace Renderer
{
class ExclusionDirective
{
  public:
    virtual ~ExclusionDirective();
    virtual bool f04(Graphics::IRenderableNode *);
    virtual bool IsMergeable();
    virtual void f0C(ExclusionDirective *);
    virtual int GetId();
};
class SubmissionGroup : public ECBase::ECDynArray<void *>
{
  public:
    SubmissionGroup();
    ~SubmissionGroup();
    bool Classify(Graphics::IRenderableNode *);
    bool RemoveObject(Graphics::IRenderableNode *);
    void ClearObjects();
    void Render(RenderContext *);
    void *FindClass(const wchar_t *);
    bool HasIncludes();
    void DeleteClasses(bool);
    void DeleteAll();
    void MergeExclusion(ExclusionDirective *);
    SubmissionStage *AddClass();
    void AddExclusion(ExclusionDirective *);
    ECBase::ECDynArray<ExclusionDirective *> unk10;
    ECBase::ECString name;
    bool unk3c;
    __forceinline int SizeOf() const;
};
} // namespace Renderer
