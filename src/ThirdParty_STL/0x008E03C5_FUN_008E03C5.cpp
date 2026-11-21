#include <windows.h>
#include <yvals.h>

void FUN_008E0D5A(LPCRITICAL_SECTION section);

// VC8 libcpmt's xmutex.obj records /O1 for this constructor.
#pragma optimize("s", on)
// Allocates and initializes the mutex critical section.
// FUNCTION: 0x008E03C5
std::_Mutex::_Mutex()
{
    _Mtx = new CRITICAL_SECTION;
    FUN_008E0D5A(static_cast<LPCRITICAL_SECTION>(_Mtx));
}
#pragma optimize("", on)
