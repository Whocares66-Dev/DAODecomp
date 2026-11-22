#include <map>
#include <string>

// Keep the reconstructed containers in the class header separate from VC8 STL.
#define std InputModeGroupHeaderStd
#include "InputModeGroup.h"
#undef std

typedef std::map<std::wstring, InputModeGroup>::_Mybase GroupTree;

// FUNCTION: 0x005FE540 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,InputModeGroup>>::_Lrotate
template<> void GroupTree::_Lrotate(_Nodeptr node)
{
    _Nodeptr pivot = _Right(node);
    _Right(node) = _Left(pivot);
    // This instantiation reads the sentinel flag at node offset 0x2d.
    if (!reinterpret_cast<const unsigned char*>(_Left(pivot))[0x2d])
        _Parent(_Left(pivot)) = node;
    _Parent(pivot) = _Parent(node);

    if (node == _Root())
        _Root() = pivot;
    else if (node == _Left(_Parent(node)))
        _Left(_Parent(node)) = pivot;
    else
        _Right(_Parent(node)) = pivot;

    _Left(pivot) = node;
    _Parent(node) = pivot;
}

template class std::_Tree<std::_Tmap_traits<std::wstring, InputModeGroup, std::less<std::wstring>, std::allocator<std::pair<const std::wstring, InputModeGroup> >, false> >;
