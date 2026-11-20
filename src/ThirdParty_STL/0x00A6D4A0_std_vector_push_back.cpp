#include <vector>
namespace Multithreading { template<class T> struct SynchSafePointer { T* a; T* b; }; }
// FUNCTION: 0x00A6D4A0 std::vector<Multithreading::SynchSafePointer<int> >::push_back
template class std::vector<Multithreading::SynchSafePointer<int> >;
