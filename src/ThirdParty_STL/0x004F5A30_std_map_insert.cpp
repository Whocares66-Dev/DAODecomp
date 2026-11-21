#include <map>
namespace Multithreading { struct SynchSafePointer { unsigned unk0, unk4; }; }
// FUNCTION: 0x004F5A30 std::_Tree<std::_Tmap_traits<unsigned int,Multithreading::SynchSafePointer>>::insert
template class std::map<unsigned int, Multithreading::SynchSafePointer>;
template class std::_Tree<std::_Tmap_traits<unsigned int,Multithreading::SynchSafePointer,std::less<unsigned int>,std::allocator<std::pair<const unsigned int,Multithreading::SynchSafePointer> >,false> >;

