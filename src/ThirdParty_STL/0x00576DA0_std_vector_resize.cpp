#define wstring VC8_wstring
#include <vector>
#undef wstring
#include "Resources.h"  // verified class header (tools/adopt.py)
namespace Multithreading {
template<class T> struct SynchSafePointer : T {
    ~SynchSafePointer() { this->Release(); }
    bool operator==(const SynchSafePointer& o) const { return this->resource == o.resource; }
    bool operator<(const SynchSafePointer& o) const { return this->resource < o.resource; }
};
}
// FUNCTION: 0x00576DA0 std::vector<Multithreading::SynchSafePointer<Resources> >::resize
template class std::vector<Multithreading::SynchSafePointer<Resources> >;
