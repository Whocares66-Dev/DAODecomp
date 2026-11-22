#include <list>
#include <utility>
#include "Elem16.h"  // verified class header (tools/adopt.py)
namespace Input { struct BindingList : Elem16 { BindingList(); BindingList(const BindingList& src) : Elem16(src) {} bool operator==(const BindingList&) const { return true; } bool operator<(const BindingList&) const { return false; } }; }
void* __cdecl operator_new(unsigned int size);

// FUNCTION: 0x00891AA0 std::list<std::pair<int const ,Input::BindingList>,std::allocator<std::pair<int const ,Input::BindingList> > >::_Buynode
template<> std::list<std::pair<const int, Input::BindingList> >::_Nodeptr
std::list<std::pair<const int, Input::BindingList> >::_Buynode(
    _Nodeptr _Next, _Nodeptr _Prev, const std::pair<const int, Input::BindingList>& _Val) {
    // This instantiation allocates the original 0x1c-byte node.
    _Nodeptr _Pnode = (_Nodeptr)operator_new(0x1c);
    int _Linkcnt = 0;
    _TRY_BEGIN
        this->_Alptr.construct(&_Nextnode(_Pnode), _Next);
        ++_Linkcnt;
        this->_Alptr.construct(&_Prevnode(_Pnode), _Prev);
        ++_Linkcnt;
        this->_Alval.construct(&_Myval(_Pnode), _Val);
    _CATCH_ALL
        if (1 < _Linkcnt)
            this->_Alptr.destroy(&_Prevnode(_Pnode));
        if (0 < _Linkcnt)
            this->_Alptr.destroy(&_Nextnode(_Pnode));
        this->_Alnod.deallocate(_Pnode, 1);
        _RERAISE;
    _CATCH_END
    return _Pnode;
}
template class std::list<std::pair<const int, Input::BindingList> >;


