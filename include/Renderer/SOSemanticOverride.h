#pragma once
#include "Renderer/ISubmissionOperation.h"
#define pad                                                                                                            \
    pad[14];                                                                                                           \
    wstring(const wchar_t *);                                                                                          \
    typedef wchar_t WideStorage
#include "Graphics/MaterialSemantic.h"
namespace Graphics { class IRenderableNode; }
#undef pad

namespace Renderer
{
class SOSemanticOverride : public ISubmissionOperation
{
  public:
    SOSemanticOverride(wchar_t *semantic);
    virtual void ExecuteOnObject(Graphics::IRenderableNode *object);
    virtual int Get();
    int semanticSlot;
    Graphics::MaterialSemantic *overrideMaterial;
    int semanticId;
};
} // namespace Renderer
