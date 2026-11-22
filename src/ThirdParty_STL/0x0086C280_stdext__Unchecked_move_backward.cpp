#include <xutility>
#include "InputMapper/Entry.h"
// FUNCTION: 0x0086C280 stdext::_Unchecked_move_backward<InputMapper::Entry*,InputMapper::Entry*>
InputMapper::Entry* (*g)(InputMapper::Entry*,InputMapper::Entry*,InputMapper::Entry*) = &stdext::_Unchecked_move_backward<InputMapper::Entry*,InputMapper::Entry*>;
