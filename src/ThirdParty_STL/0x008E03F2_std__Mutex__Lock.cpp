// Candidate for 0x008E03F2 std::_Mutex::_Lock. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.

#include <yvals.h>

struct _Rmtx;
extern "C" void __cdecl _Mtxlock(_Rmtx*);

#pragma optimize("s", on)
// FUNCTION: 0x008E03F2 std::_Mutex::_Lock
void std::_Mutex::_Lock()
{
	_Mtxlock((_Rmtx*)_Mtx);
}
#pragma optimize("", on)
