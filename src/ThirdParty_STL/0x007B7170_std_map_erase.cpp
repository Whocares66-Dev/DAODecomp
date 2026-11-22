#include <map>
namespace Multithreading { template<class T> class SynchSafePointer { public: T* p; int extra; ~SynchSafePointer() { Release(); } void Release(); }; }
// FUNCTION: 0x007B7170 std::_Tree<std::_Tmap_traits<unsigned int,Multithreading::SynchSafePointer<int>>>::erase
template class std::_Tree<std::_Tmap_traits<unsigned int,Multithreading::SynchSafePointer<int>,std::less<unsigned int>,std::allocator<std::pair<const unsigned int,Multithreading::SynchSafePointer<int> > >,false> >;

