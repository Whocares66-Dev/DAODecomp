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


class AddInsManager {
public:
    template<class T> void VectorClear(bool freeStorage);
};

// FUNCTION: 0x005F8ED0
template<class T> void AddInsManager::VectorClear(bool freeStorage)
{
    std::vector<T>& v = *(std::vector<T>*)this;
    if (freeStorage) {
        v.erase(v.begin(), v.end());
        std::vector<T> tmp;
        tmp.swap(v);
    } else {
        if (!v.empty()) {
            v.resize(0);
        }
    }
}

template void AddInsManager::VectorClear<AddInXmlEntry>(bool);
