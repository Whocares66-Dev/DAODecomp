#pragma once

extern "C" void _ReadWriteBarrier();
extern "C" void __cdecl _invalid_parameter_noinfo();
#pragma intrinsic(_ReadWriteBarrier)
#include "ECBase/ECDynArray.h"
namespace Graphics
{
class IRenderableNode;
}

namespace Renderer
{
class RenderContext;
class SubmissionQueue
{
  public:
    virtual ~SubmissionQueue(); // slot 0, 0x0046D250
    virtual void AddAll(ECBase::ECDynArray<Graphics::IRenderableNode *> *items) = 0;
    virtual void Submit(Graphics::IRenderableNode *item) = 0;
    virtual void Remove(ECBase::ECDynArray<Graphics::IRenderableNode *> *objects) = 0;
    virtual void Render(RenderContext *drawContext) = 0;
    virtual void Clear() = 0;
    SubmissionQueue(int type);
    static void *Create(int type);
    union {
        int unk4;
        int kind;
    }; // +0x4
  protected:
    // The base slot is pure; concrete queues fold this implementation together.
    __forceinline void AddAllItems(ECBase::ECDynArray<Graphics::IRenderableNode *> *items)
    {
        std::vector<Graphics::IRenderableNode *> &v = *items;
        unsigned count = v.size();
        Graphics::IRenderableNode **base;
        if (!v.empty())
            base = &v.front();
        else
            base = 0;
        for (unsigned i = 0; i < count; ++i)
        {
            Submit(base[i]);
        }
    }
};
} // namespace Renderer
