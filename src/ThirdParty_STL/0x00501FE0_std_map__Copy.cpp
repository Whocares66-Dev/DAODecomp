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

namespace Multithreading { struct SynchSafePointer { virtual void vf() {} int d[1]; SynchSafePointer() {} SynchSafePointer(const SynchSafePointer& o) { d[0] = o.d[0]; } SynchSafePointer& operator=(const SynchSafePointer& o) { d[0] = o.d[0]; return *this; } ~SynchSafePointer() {} bool operator==(const SynchSafePointer& o) const { return d[0] == o.d[0]; } bool operator<(const SynchSafePointer& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x00501FE0 std::_Tree<std::_Tmap_traits<unsigned int,Multithreading::SynchSafePointer>>::_Copy
template class std::map<unsigned int,Multithreading::SynchSafePointer >; template class std::_Tree<std::_Tmap_traits<unsigned int,Multithreading::SynchSafePointer,std::less<unsigned int >,std::allocator<std::pair<const unsigned int,Multithreading::SynchSafePointer > >,false > >;
