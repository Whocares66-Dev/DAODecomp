// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include <list>

class CLCDBase;
typedef std::list<CLCDBase *> LCD_OBJECT_LIST;

template <>
void std::allocator<CLCDBase *>::construct(CLCDBase **, CLCDBase *const &);

// Allocates a list node and constructs its links and its LCD object pointer.
// FUNCTION: 0x008998E0 std::list<CLCDBase*>::_Buynode
template LCD_OBJECT_LIST::_Nodeptr LCD_OBJECT_LIST::_Buynode(_Nodeptr, _Nodeptr,
                                                             CLCDBase *const &);
