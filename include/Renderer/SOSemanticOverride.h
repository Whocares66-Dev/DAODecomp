#pragma once
#include "Renderer/ISubmissionOperation.h"

namespace Graphics
{
class MaterialSemantic;
}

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
