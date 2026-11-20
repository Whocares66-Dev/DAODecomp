// Candidate for 0x0056C690 std::pair<Multithreading::SynchSafePointer<?>,StringMap<?>>::pair.
#include <utility>

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    SynchSafePointer(void* object = 0);
    ~SynchSafePointer();
    int unk0;
    int unk4;
};
}

struct Pred { int value; Pred() : value(0) {} };

template<class T> class StringMap {
public:
    StringMap(T pred = T());
    ~StringMap();
};

// FUNCTION: 0x0056C690 std::pair<Multithreading::SynchSafePointer<int>,StringMap<Pred>>::pair
template class std::pair<Multithreading::SynchSafePointer<int>, StringMap<Pred> >;


