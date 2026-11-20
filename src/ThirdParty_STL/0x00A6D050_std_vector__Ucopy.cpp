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
    void* target;
    unsigned char weak;
    unsigned char pad[3];
    SynchSafePointer();
    SynchSafePointer(const SynchSafePointer&);
    ~SynchSafePointer();
};
}

// FUNCTION: 0x00A6D050 std::vector<Multithreading::SynchSafePointer<int>>::_Ucopy
template class std::vector<Multithreading::SynchSafePointer<int> >;
