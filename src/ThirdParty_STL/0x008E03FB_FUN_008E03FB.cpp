#include <yvals.h>
struct _Rmtx;
extern "C" void __cdecl _Mtxunlock(_Rmtx*);
#pragma optimize("s", on)
// FUNCTION: 0x008E03FB
void std::_Mutex::_Unlock()
{
    _Mtxunlock((_Rmtx*)_Mtx);
}
#pragma optimize("", on)
