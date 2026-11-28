// Candidate for 0x004E78B0 NameEntryPool::ReleaseEntry.

#include "Multithreading/Mutex.h"      // verified class header (tools/adopt.py)
#include "Multithreading/ScopedLock.h" // verified class header (tools/adopt.py)
namespace std
{
class wstring
{
  public:
    int pad[7];
    ~wstring();
};
} // namespace std

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ScriptVariableNames
{
class Entry
{
  public:
    char pad0[0xC];
    std::wstring name;
};
} // namespace ScriptVariableNames

namespace std
{
template <class T> class vector
{
  public:
    int unk0;
    T *first;
    T *last;
    T *end_;
    static T s_default;
    unsigned int size() const
    {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    T &operator[](unsigned int n)
    {
        if (!(n < size()))
            _invalid_parameter_noinfo();
        return *(first + n);
    }
    T &Get(unsigned int i)
    {
        if (i < size())
            return (*this)[i];
        return s_default;
    }
};
} // namespace std

namespace Multithreading
{
}

class Core
{
  public:
    template <class T> int VectorIndexOf(T *value);
};

class NameEntryPool
{
  public:
    char pad0[0x10];
    std::vector<ScriptVariableNames::Entry *> slots;
    unsigned int inUse;
    Multithreading::Mutex mutex;
    void ReleaseEntry(ScriptVariableNames::Entry **p);
};

// FUNCTION: 0x004E78B0
void NameEntryPool::ReleaseEntry(ScriptVariableNames::Entry **p)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = ((Core *)&slots)->VectorIndexOf<unsigned int>((unsigned int *)p);
    if (idx == 0xffffffff)
        return;
    if (idx >= inUse)
        return;
    (*p)->~Entry();
    inUse = inUse - 1;
    slots.Get(idx) = slots.Get(inUse);
    slots.Get(inUse) = *p;
    *p = 0;
}
