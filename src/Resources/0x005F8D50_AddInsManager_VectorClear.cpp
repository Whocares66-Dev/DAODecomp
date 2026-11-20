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

struct AddInRecord { std::wstring w; int d[162];  ~AddInRecord(); AddInRecord(); bool operator==(const AddInRecord& o) const { return d[0] == o.d[0]; } bool operator<(const AddInRecord& o) const { return d[0] < o.d[0]; } };

class AddInsManager {
public:
    template<class T> void VectorClear(bool freeStorage);
};

// FUNCTION: 0x005F8D50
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

template void AddInsManager::VectorClear<AddInRecord>(bool);
