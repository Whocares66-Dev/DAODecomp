#include <map>
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
 void* target; unsigned char weak;
 void Release();
 ~SynchSafePointer() { Release(); }
};
}
// FUNCTION: 0x004F3870 std::_Tree<std::_Tmap_traits<unsigned int,Multithreading::SynchSafePointer<int>>>::erase
template class std::_Tree<std::_Tmap_traits<unsigned int,Multithreading::SynchSafePointer<int>,std::less<unsigned int>,std::allocator<std::pair<const unsigned int,Multithreading::SynchSafePointer<int> > >,false> >;
