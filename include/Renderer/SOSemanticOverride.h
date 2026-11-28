#pragma once
#include "Renderer/ISubmissionOperation.h"
#define pad                                                                                                            \
    pad[14];                                                                                                           \
    wstring(const wchar_t *);                                                                                          \
    typedef wchar_t WideStorage
#include "Graphics/MaterialSemantic.h"
#undef pad
#include "MaterialObjectRef.h"

namespace Renderer
{
class SOSemanticOverride : public ISubmissionOperation
{
  public:
    SOSemanticOverride(wchar_t *semantic);
    virtual void ExecuteOnObject(void *object);
    virtual int Get();
    int fieldC;
    int field10;
    int field14;
};
} // namespace Renderer
