#include <exception>
#include <xstring>
#define explicit explicit __declspec(noinline)
#include <stdexcept>
#undef explicit
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
__forceinline const std::string &ready(const std::string &s)
{
    _ReadWriteBarrier();
    return s;
}
#undef _THROW
#define _THROW(x, y) throw x(ready(y))
#include <list>
// Checks and increases a list's element count.
// FUNCTION: 0x00899D30 std::list<int>::_Incsize
template class std::list<int>;
