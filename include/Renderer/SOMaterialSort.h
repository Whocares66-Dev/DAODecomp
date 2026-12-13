#pragma once
#include "Renderer/ISubmissionOperation.h"

#include "Graphics/MaterialSemantic.h"

namespace Graphics
{
class IRenderableNode;
}
namespace Renderer
{

class SOMaterialSort : public ISubmissionOperation
{
  public:
    struct Less
    {
        bool operator()(Graphics::IRenderableNode *a, Graphics::IRenderableNode *b) const;
    };

    virtual void Execute(
        ECBase::ECDynArray<Graphics::IRenderableNode *> *nodes); // override slot 1, matched, 0x00472230
    SOMaterialSort();
    virtual int Get();
};
} // namespace Renderer
