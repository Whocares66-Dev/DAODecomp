#include "AddInItem.h"  // verified class header (tools/adopt.py)
#include <iosfwd>
// AddInItem.h supplies std::pair; avoid redeclaring it in utility.
#define _UTILITY_
namespace std { template<class T> void swap(T&, T&); }
#include <xutility>
// FUNCTION: 0x0049FDF0 stdext::_Unchecked_move_backward<AddInItem*,AddInItem*>
AddInItem* (*g_0_0)(AddInItem*, AddInItem*, AddInItem*) = &stdext::_Unchecked_move_backward<AddInItem*, AddInItem*>;
