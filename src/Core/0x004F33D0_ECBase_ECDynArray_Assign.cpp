#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h" // verified class header (tools/adopt.py)
namespace std
{
void *_Copy_opt(void *first, void *last, void *dest);
}

namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    void *Assign(const void *other);
    void clear();
    T *uninitialized_copy(void *first, void *last, void *dest);
    char FUN_00A4ED30(unsigned int n);
    T *first;
    T *last;
    T *end;
};
} // namespace ECBase

// FUNCTION: 0x004F33D0
template <> void *ECBase::ECDynArray<Math::VectorUA4f>::Assign(const void *other)
{
    ECDynArray<Math::VectorUA4f> *src = (ECDynArray<Math::VectorUA4f> *)other;
    if (this == src)
    {
        return this;
    }
    unsigned int n = src->first == 0 ? 0 : (unsigned int)(src->last - src->first);
    if (n == 0)
    {
        clear();
        return this;
    }
    Math::VectorUA4f *ofirst = src->first;
    Math::VectorUA4f *olast = src->last;
    unsigned int cur = first == 0 ? 0 : (unsigned int)(last - first);
    if (n <= cur)
    {
        std::_Copy_opt(ofirst, olast, first);
        last = first + (src->first == 0 ? 0 : (unsigned int)(src->last - src->first));
        return this;
    }
    unsigned int cap = first == 0 ? 0 : (unsigned int)(end - first);
    if (n <= cap)
    {
        unsigned int cnt = first == 0 ? 0 : (unsigned int)(last - first);
        Math::VectorUA4f *mid = src->first + cnt;
        std::_Copy_opt(src->first, mid, first);
        last = uninitialized_copy(mid, src->last, last);
    }
    else
    {
        if (first != 0)
        {
            ::operator delete(first);
        }
        unsigned int m = src->first == 0 ? 0 : (unsigned int)(src->last - src->first);
        if (FUN_00A4ED30(m) != 0)
        {
            last = uninitialized_copy(src->first, src->last, first);
        }
    }
    return this;
}
