#pragma once
namespace Graphics { class IRenderableNode; }

extern "C" void _ReadWriteBarrier();
extern "C" void __cdecl _invalid_parameter_noinfo();
#pragma intrinsic(_ReadWriteBarrier)

namespace Renderer
{
class SubmissionQueue
{
  public:
    virtual ~SubmissionQueue(); // slot 0, 0x0046D250
    virtual void AddAll(void *items) = 0;
    virtual void Submit(Graphics::IRenderableNode *item) = 0;
    virtual void Remove(void *objects) = 0;
    virtual void Render(void *drawContext) = 0;
    virtual void Clear() = 0;
    SubmissionQueue(int type);
    static void *Create(int type);
    union {
        int unk4;
        int kind;
    }; // +0x4
  protected:
    // The base slot is pure; concrete queues fold this implementation together.
    __forceinline void AddAllItems(void *items)
    {
        void **first = ((void ***)items)[1];
        int count;
        if (first == 0)
        {
            count = 0;
        }
        else
        {
            count = ((int)((char *)((void ***)items)[2] - (char *)first)) >> 2;
        }
        _ReadWriteBarrier();
        if (first != 0 && ((unsigned)(((void ***)items)[2] - first) > 0))
        {
            if (first > ((void ***)items)[2])
                _invalid_parameter_noinfo();
            if (first >= ((void ***)items)[2])
                _invalid_parameter_noinfo();
            items = first;
        }
        else
        {
            items = 0;
        }
        for (unsigned i = 0; i < (unsigned)count; ++i)
        {
            Submit(((void **)items)[i]);
        }
    }
};
} // namespace Renderer
