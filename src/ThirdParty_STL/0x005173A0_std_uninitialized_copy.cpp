#include <vector>
namespace Multithreading { struct SynchSafePointer { int d[8]; bool operator==(const SynchSafePointer& o) const { return d[0] == o.d[0]; } bool operator<(const SynchSafePointer& o) const { return d[0] < o.d[0]; } }; }
// FUNCTION: 0x005173A0 std::vector<Multithreading::SynchSafePointer>::_Ucopy
template class std::vector<Multithreading::SynchSafePointer>;
