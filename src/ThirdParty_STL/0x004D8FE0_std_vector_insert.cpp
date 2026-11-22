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
#include "Elem16.h"  // verified class header (tools/adopt.py)

// Preserve this vector instantiation's original 16-byte stride without
// changing the verified Elem16 layout.
namespace std {
template<> void vector<Elem16>::_Insert_n(iterator, size_type, const Elem16&);

template<> inline vector<Elem16>::size_type vector<Elem16>::size() const
{
    return _Myfirst == 0 ? 0 :
        (reinterpret_cast<const char*>(_Mylast) - reinterpret_cast<const char*>(_Myfirst)) >> 4;
}

template<> inline _Vector_const_iterator<Elem16, allocator<Elem16> >::difference_type
_Vector_const_iterator<Elem16, allocator<Elem16> >::operator-(const _Myt& right) const
{
    _SCL_SECURE_VALIDATE(this->_Mycont != NULL && this->_Mycont == right._Mycont);
    return (reinterpret_cast<const char*>(_Myptr) - reinterpret_cast<const char*>(right._Myptr)) >> 4;
}

template<> inline _Vector_const_iterator<Elem16, allocator<Elem16> >::_Myt&
_Vector_const_iterator<Elem16, allocator<Elem16> >::operator+=(difference_type offset)
{
    _SCL_SECURE_VALIDATE(this->_Mycont != NULL);
    Elem16* next = reinterpret_cast<Elem16*>(reinterpret_cast<char*>(_Myptr) + (offset << 4));
    _SCL_SECURE_VALIDATE_RANGE(next <= ((_Myvec*)this->_Mycont)->_Mylast &&
        next >= ((_Myvec*)this->_Mycont)->_Myfirst);
    _Myptr = next;
    return *this;
}
}

// FUNCTION: 0x004D8FE0 std::vector<Elem16>::insert
template std::vector<Elem16>::iterator std::vector<Elem16>::insert(std::vector<Elem16>::iterator, const Elem16&);