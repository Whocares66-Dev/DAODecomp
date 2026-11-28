#include "Multithreading/Mutex.h" // verified class header (tools/adopt.py)
#include "SwapRemoveList.h"       // verified class header (tools/adopt.py)
namespace ECBase
{
template <class T> struct ECDynArray
{
    static T s_default;
};
} // namespace ECBase

namespace std
{
template <class T> struct vector
{
    int unk0;
    T *first;
    T *last;
    int unkC;
    unsigned int size();
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
    unsigned int inl_size() const
    {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    __forceinline T &operator[](unsigned int i)
    {
        if (!(i < inl_size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T &At(unsigned int i)
    {
        if (i < inl_size())
            return (*this)[i];
        return *(T *)&ECBase::ECDynArray<void *>::s_default;
    }
};
} // namespace std
namespace Multithreading
{
}

class CCCreatureMember80C
{
  public:
    std::vector<unsigned int> list0;
    std::vector<void *> list10;
    int unk20;
    Multithreading::Mutex mutex24;
    ~CCCreatureMember80C();
};
// FUNCTION: 0x006AF790
CCCreatureMember80C::~CCCreatureMember80C()
{
    reinterpret_cast<SwapRemoveList *>(this)->Clear();
    unsigned int i = 0;
    if (list0.size() > 0)
    {
        do
        {
            ::operator delete((void *)list0.At(i));
            ++i;
        } while (i < list0.size());
    }
}
