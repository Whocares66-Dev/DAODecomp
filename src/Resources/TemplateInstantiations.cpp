#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>
#include "PrereqItem.h"
#include "AddInXmlEntry.h"

class AddInsManager
{
  public:
    template <class T> void VectorClear(bool freeStorage);
};

namespace ECBase
{
template <class K, class V> struct ECHashMap
{
    V *Find(const K &key);
};
} // namespace ECBase

namespace Gff4
{
class FlatFile
{
  public:
    char pad0[0x40];
    void *GetOffsetFirstRefAt(void *__restrict out, unsigned int offset);
};
} // namespace Gff4

// From src/Resources/0x005F8ED0_AddInsManager_VectorClear.cpp
// FUNCTION: 0x005F8ED0
template <class T> void AddInsManager::VectorClear(bool freeStorage)
{
    std::vector<T> &v = *(std::vector<T> *)this;
    if (freeStorage)
    {
        v.erase(v.begin(), v.end());
        std::vector<T> tmp;
        tmp.swap(v);
    }
    else
    {
        if (!v.empty())
        {
            v.resize(0);
        }
    }
}

template void AddInsManager::VectorClear<AddInXmlEntry>(bool);

// From src/Resources/0x00A2AEE0_Gff4_FlatFile_GetOffsetFirstRefAt.cpp
// FUNCTION: 0x00A2AEE0
void *Gff4::FlatFile::GetOffsetFirstRefAt(void *__restrict out, unsigned int offset)
{
    unsigned int k = *(volatile unsigned int *)&offset;
    ECBase::ECHashMap<unsigned int, unsigned short> *map =
        (ECBase::ECHashMap<unsigned int, unsigned short> *)((char *)this + 0x40);
    offset = k;
    unsigned short *p = map->Find(offset);
    unsigned int value = *p;
    ((unsigned int *)out)[1] = k;
    ((void **)out)[0] = this;
    ((unsigned int *)out)[2] = value;
    return out;
}
