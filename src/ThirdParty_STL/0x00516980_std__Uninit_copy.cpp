#include <vector>
#include <algorithm>
#include <memory>

namespace Multithreading {
class SynchSafePointer {
public:
    SynchSafePointer(const SynchSafePointer& other);
    ~SynchSafePointer();
    int pad[2];
};
}

// FUNCTION: 0x00516980 std::_Uninit_copy<Multithreading::SynchSafePointer*,Multithreading::SynchSafePointer*>
template Multithreading::SynchSafePointer* std::_Uninit_copy(
    Multithreading::SynchSafePointer*, Multithreading::SynchSafePointer*,
    Multithreading::SynchSafePointer*, std::_Nonscalar_ptr_iterator_tag,
    std::_Range_checked_iterator_tag);
