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
        Graphics::IRenderableNode **first = items->RawFirst();
        Graphics::IRenderableNode **last = items->RawLast();
        int count;
        if (first == 0)
        {
            count = 0;
        }
        else
        {
            count = ((int)((char *)last - (char *)first)) >> 2;
        }
        _ReadWriteBarrier();
        Graphics::IRenderableNode **data;
        if (first != 0 && ((unsigned)(last - first) > 0))
        {
            if (first > last)
                _invalid_parameter_noinfo();
            if (first >= last)
                _invalid_parameter_noinfo();
            data = first;
        }
        else
        {
            data = 0;
        }
        for (unsigned i = 0; i < (unsigned)count; ++i)
        {
            Submit(data[i]);
        }
    }
};
} // namespace Renderer
