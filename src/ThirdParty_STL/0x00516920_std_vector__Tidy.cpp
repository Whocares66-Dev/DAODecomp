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
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

// FUNCTION: 0x00516920 std::vector<Multithreading::SynchSafePointer<int>>::_Tidy
template class std::vector<Multithreading::SynchSafePointer<int> >;
