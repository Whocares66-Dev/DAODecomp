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
    SynchSafePointer(const SynchSafePointer& other);
    ~SynchSafePointer();
    int object;
    int refCount;
};
}

// FUNCTION: 0x00A6CCE0 std::_Uninit_copy<Multithreading::SynchSafePointer<?>*,Multithreading::SynchSafePointer<?>*>
void* g_0_0 = (void*)(Multithreading::SynchSafePointer<int>*(*)(Multithreading::SynchSafePointer<int>*, Multithreading::SynchSafePointer<int>*, Multithreading::SynchSafePointer<int>*, std::allocator<Multithreading::SynchSafePointer<int>>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_copy<Multithreading::SynchSafePointer<int>*, Multithreading::SynchSafePointer<int>*, std::allocator<Multithreading::SynchSafePointer<int>>>;
