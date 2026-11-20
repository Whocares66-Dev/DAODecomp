#include <algorithm>

class Resources {
public:
    int unk0;
    Resources& operator=(const Resources&);
};

namespace Multithreading {
template<class T> struct SynchSafePointer;
template<> struct SynchSafePointer<Resources> : Resources {};
}

// FUNCTION: 0x005736D0 std::_Copy_opt<Multithreading::SynchSafePointer<Resources>*>
template Multithreading::SynchSafePointer<Resources>* std::_Copy_opt(
    Multithreading::SynchSafePointer<Resources>*,
    Multithreading::SynchSafePointer<Resources>*,
    Multithreading::SynchSafePointer<Resources>*,
    std::random_access_iterator_tag,
    std::_Nonscalar_ptr_iterator_tag,
    std::_Range_checked_iterator_tag);
