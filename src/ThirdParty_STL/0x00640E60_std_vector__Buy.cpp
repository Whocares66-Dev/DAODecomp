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

// FUNCTION: 0x00640E60 std::vector<Elem16>::_Buy
template<> __declspec(noinline) bool std::vector<Elem16>::_Buy(size_type _Capacity)
{
    _Myfirst = 0, _Mylast = 0, _Myend = 0;
    if (_Capacity == 0)
        return false;
    else if (0x0fffffffU < _Capacity)
        _Xlen();
    else
    {
        // This instantiation uses the original binary's 16-byte storage stride.
        typedef unsigned char Storage[16];
        _Myfirst = reinterpret_cast<Elem16*>(std::_Allocate(_Capacity, static_cast<Storage*>(0)));
        _Mylast = _Myfirst;
        _Myend = reinterpret_cast<Elem16*>(reinterpret_cast<char*>(_Myfirst) + _Capacity * 16);
    }
    return true;
}

template std::vector<Elem16>::vector(const std::vector<Elem16>&);
