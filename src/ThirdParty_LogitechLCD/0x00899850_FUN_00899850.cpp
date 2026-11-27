// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include <list>

class CLCDBase;

// Allocates a list sentinel and points both links back to it.
// FUNCTION: 0x00899850 std::list<CLCDBase*>::_Buynode
template class std::list<CLCDBase *>;
