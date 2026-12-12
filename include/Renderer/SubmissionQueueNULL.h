#pragma once

#include "Renderer/SubmissionQueue.h"

namespace Renderer
{
class RenderContext;
class SubmissionQueueNULL : public SubmissionQueue
{
  public:
    virtual void AddAll(ECBase::ECDynArray<Graphics::IRenderableNode *> *items)
    {
        AddAllItems(items);
    }
    SubmissionQueueNULL();
    virtual ~SubmissionQueueNULL();
    virtual void Submit(Graphics::IRenderableNode *obj);
    virtual void Remove(ECBase::ECDynArray<Graphics::IRenderableNode *> *objects);
    virtual void Render(RenderContext *drawContext);
    virtual void Clear();
    int depthWriteId;                                      // +0x08
    int opaqueDepthWriteId;                                // +0x0C
    int depthWriteLowLodId;                                // +0x10
    unsigned __int64 lowLodMask;                           // +0x18
    ECBase::ECDynArray<Graphics::IRenderableNode *> items; // +0x20 (Remove: RemoveValue 0x004E9640, Clear 0x0086B9A0)
};
} // namespace Renderer
