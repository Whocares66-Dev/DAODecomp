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

#include "AddInsManager.h"
#include "Gff4/FlatFile.h"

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
Gff4::FlatListRef *Gff4::FlatFile::GetOffsetFirstRefAt(Gff4::FlatListRef *__restrict out, unsigned int offset)
{
    unsigned int k = *(volatile unsigned int *)&offset;
    offset = k;
    unsigned int *p = refs.Find(offset);
    unsigned int value = *(unsigned short *)p;
    ((unsigned int *)out)[1] = k;
    ((void **)out)[0] = this;
    ((unsigned int *)out)[2] = value;
    return out;
}
