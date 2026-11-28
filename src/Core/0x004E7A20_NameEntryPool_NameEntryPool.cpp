#include "Multithreading/Mutex.h" // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase
{
template <class T> struct ECDynArray
{
    static T s_default;
};
} // namespace ECBase

namespace std
{
template <class T> class vector
{
  public:
    int unk0;
    T *first;
    T *last;
    T *end;
    unsigned size();
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
    unsigned isize() const
    {
        return first == 0 ? 0 : (unsigned)(last - first);
    }
    T &operator[](unsigned n)
    {
        if (!(n < isize()))
            _invalid_parameter_noinfo();
        return *(first + n);
    }
    T &Get(unsigned i)
    {
        if (i < isize())
            return (*this)[i];
        return ECBase::ECDynArray<T>::s_default;
    }
};
} // namespace std

namespace Multithreading
{
}

class NameEntryPool
{
  public:
    std::vector<void *> blocks;
    std::vector<void *> names;
    unsigned inUse;
    Multithreading::Mutex mutex;
    void ReleaseAllEntries();
    ~NameEntryPool();
};

// FUNCTION: 0x004E7A20
NameEntryPool::~NameEntryPool()
{
    ReleaseAllEntries();
    unsigned i = 0;
    if (blocks.size() > 0)
    {
        do
        {
            ::operator delete(blocks.Get(i));
            ++i;
        } while (i < blocks.size());
    }
}
