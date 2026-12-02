#pragma once

#include "Renderer/SubmissionQueue.h"
#include <vector>
#include "ECBase/ECDynArray.h"
namespace Graphics
{
class RenderObject;
class IRenderableNode;
} // namespace Graphics
namespace PtrVector_AtOrDefault
{
extern Graphics::RenderObject *s_default;
}
namespace std
{
template <> vector<Graphics::RenderObject *>::vector(size_type);
template <> void vector<Graphics::RenderObject *>::_Tidy() throw();
template <> void vector<unsigned>::push_back(const unsigned &);
} // namespace std
namespace Renderer
{
class SubmissionQueueNULL : public SubmissionQueue
{
  public:
    virtual void AddAll(void *items)
    {
        AddAllItems(items);
    }
    SubmissionQueueNULL();
    virtual ~SubmissionQueueNULL();
    virtual void Submit(void *obj);
    virtual void Remove(void *objects);
    virtual void Render(void *drawContext);
    virtual void Clear();
    int f8, fC, f10, f14, f18, f1C;
    ECBase::ECDynArray<Graphics::IRenderableNode *> items; // +0x20 (Remove: RemoveValue 0x004E9640, Clear 0x0086B9A0)
};
} // namespace Renderer
