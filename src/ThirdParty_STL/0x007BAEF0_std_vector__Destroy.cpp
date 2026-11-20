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

namespace Multithreading {
template<class T>
class SynchSafePointer {
public:
    int unk0;
    int unk4;
    ~SynchSafePointer() { Release(); }
    void Release();
};
}

namespace GUI { namespace HeadPreset {
struct ModelWeight {
    Multithreading::SynchSafePointer<int> ptr;
    int weight;
    bool operator==(const ModelWeight& o) const { return weight == o.weight; }
    bool operator<(const ModelWeight& o) const { return weight < o.weight; }
};
} }

// FUNCTION: 0x007BAEF0 std::vector<GUI::HeadPreset::ModelWeight>::_Destroy
template class std::vector<GUI::HeadPreset::ModelWeight>;
