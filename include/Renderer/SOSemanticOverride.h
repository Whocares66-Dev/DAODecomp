#pragma once
#include "Renderer/ISubmissionOperation.h"
#define pad                                                                                                            \
    pad[14];                                                                                                           \
    wstring(const wchar_t *);                                                                                          \
    typedef wchar_t WideStorage
#include "Graphics/MaterialSemantic.h"
#undef pad

namespace Renderer
{
class SOSemanticOverride : public ISubmissionOperation
{
  public:
    SOSemanticOverride(wchar_t *semantic);
    virtual void ExecuteOnObject(void *object);
    virtual int Get();
    int semanticSlot;
    Graphics::MaterialSemantic *overrideMaterial;
    int semanticId;
};
} // namespace Renderer
