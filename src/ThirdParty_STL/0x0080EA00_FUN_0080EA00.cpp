#pragma inline_depth(255)
#include <map>
#include <string>
namespace std { template<> basic_string<wchar_t>::~basic_string(); }
namespace Multithreading {
template<class T> struct SynchSafePointer {
    void* target;
    unsigned char weak;
    void Release();
    ~SynchSafePointer() throw() { Release(); }
};
}
// Erases a tree node and rebalances the tree.
// FUNCTION: 0x0080EA00 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,Multithreading::SynchSafePointer<int>>>::erase
template class std::_Tree<std::_Tmap_traits<std::wstring,Multithreading::SynchSafePointer<int>,std::less<std::wstring>,std::allocator<std::pair<const std::wstring,Multithreading::SynchSafePointer<int> > >,false> >;
