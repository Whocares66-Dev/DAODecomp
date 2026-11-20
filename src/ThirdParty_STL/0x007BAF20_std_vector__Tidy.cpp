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
template<class T> class SynchSafePointer {
public:
    T* ptr;
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace GUI { namespace HeadPreset {
struct ModelWeight {
    Multithreading::SynchSafePointer<int> tex;
    float weight;
    int unk8;
};
} }

// FUNCTION: 0x007BAF20 std::vector<GUI::HeadPreset::ModelWeight>::_Tidy
template class std::vector<GUI::HeadPreset::ModelWeight>;
