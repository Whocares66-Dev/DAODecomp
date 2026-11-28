#pragma once

#include "Renderer/SubmissionQueue.h"
#include <vector>
namespace Graphics
{
class RenderObject;
}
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
    std::vector<Graphics::RenderObject *> items;
};
} // namespace Renderer
