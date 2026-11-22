// The verified header's compact STL declarations coexist with VC's templates.
#define _Tree InputModeTree
#define map InputModeMap
#define wstring InputModeString
#include "InputModeGroup.h"
#undef wstring
#undef map
#undef _Tree
#include <map>
#include <string>

typedef std::_Tree<std::_Tmap_traits<std::wstring, InputModeGroup,
    std::less<std::wstring>,
    std::allocator<std::pair<const std::wstring, InputModeGroup> >, false> > InputModeRotationTree;

// FUNCTION: 0x006EAF90 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,InputModeGroup>>::_Lrotate
template<> __declspec(noinline) void InputModeRotationTree::_Lrotate(_Nodeptr _Wherenode)
{
    _Nodeptr _Pnode = _Right(_Wherenode);
    _Right(_Wherenode) = _Left(_Pnode);
    // This compiled specialization uses the historical node's nil flag at 0x39.
    if (!*(unsigned char*)((char*)_Left(_Pnode) + 0x39))
        _Parent(_Left(_Pnode)) = _Wherenode;
    _Parent(_Pnode) = _Parent(_Wherenode);
    if (_Wherenode == _Root())
        _Root() = _Pnode;
    else if (_Wherenode == _Left(_Parent(_Wherenode)))
        _Left(_Parent(_Wherenode)) = _Pnode;
    else
        _Right(_Parent(_Wherenode)) = _Pnode;
    _Left(_Pnode) = _Wherenode;
    _Parent(_Wherenode) = _Pnode;
}
struct EmitInputModeRotation : InputModeRotationTree { void rotate(void* p) { _Lrotate((_Nodeptr)p); } };
void EmitRotation(EmitInputModeRotation* tree, void* node) { tree->rotate(node); }


