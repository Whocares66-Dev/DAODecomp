#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "Renderer/FrameBufferFilter.h"

using ECBase::ECDynArray;

// FrameBufferStage deletes its filters through this folded pointer-array
// implementation.
// FUNCTION: 0x0081EEB0
template <> inline __declspec(noinline) void ECDynArray<Renderer::FrameBufferFilter *>::DeleteAll(bool release)
{
    const size_t count = size();
    for (size_t i = 0; i < count; ++i)
    {
        Renderer::FrameBufferFilter *filter = ElementAt(i);
        if (filter != 0)
        {
            delete filter;
        }
    }
    if (release)
    {
        clear();
        std::vector<Renderer::FrameBufferFilter *>().swap(*this);
    }
    else
    {
        resize(0, 0);
    }
}
extern __declspec(selectany) void (ECDynArray<Renderer::FrameBufferFilter *>::*const g_emit_FBFilterPtr_DeleteAll)(
    bool) = &ECDynArray<Renderer::FrameBufferFilter *>::DeleteAll;
