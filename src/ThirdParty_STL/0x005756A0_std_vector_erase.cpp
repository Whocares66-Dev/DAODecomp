#include <vector>
// Keep the header's compact string declaration separate from the VC8 STL.
#define std ResourcesHeaderStd
#include "Resources.h"
#undef std

inline Resources::~Resources() { Release(); }

namespace Multithreading {
template<class T> struct SynchSafePointer : T {
    ~SynchSafePointer() {}
    bool operator==(const SynchSafePointer& o) const { return this->resource == o.resource; }
    bool operator<(const SynchSafePointer& o) const { return this->resource < o.resource; }
};
}
// FUNCTION: 0x005756A0 std::vector<Multithreading::SynchSafePointer<Resources> >::erase
template class std::vector<Multithreading::SynchSafePointer<Resources> >;
