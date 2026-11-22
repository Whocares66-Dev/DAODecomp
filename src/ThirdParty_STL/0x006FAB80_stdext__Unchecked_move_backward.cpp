#include "CSAreaList.h"
#include <algorithm>
#include <utility>

// FUNCTION: 0x006FAB80 stdext::_Unchecked_move_backward<CSAreaList::Entry*,CSAreaList::Entry*>
CSAreaList::Entry* (*g_0_0)(CSAreaList::Entry*, CSAreaList::Entry*, CSAreaList::Entry*) =
    &stdext::_Unchecked_move_backward<CSAreaList::Entry*, CSAreaList::Entry*>;
