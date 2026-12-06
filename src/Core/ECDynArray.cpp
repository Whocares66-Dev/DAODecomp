// Bucket A ECDynArray instantiations for FloatyLayer (0x0063C140..0x0063C4B0).

#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"

class IconFloaty;
class MessageFloaty;
class OffscreenIndicatorFloaty;
class ActionBarFloaty;
class StatsFloaty;
class DebugWorldSpaceTextFloaty;

// FUNCTION: 0x0063C140 ECBase::ECDynArray<StatsFloaty* >::operator[]
template __declspec(noinline) StatsFloaty *&ECBase::ECDynArray<StatsFloaty *>::operator[](unsigned int);

// FUNCTION: 0x0063C170 ECBase::ECDynArray<MessageFloaty* >::operator[]
template __declspec(noinline) MessageFloaty *&ECBase::ECDynArray<MessageFloaty *>::operator[](unsigned int);

// FUNCTION: 0x0063C1A0 ECBase::ECDynArray<IconFloaty* >::operator[]
template __declspec(noinline) IconFloaty *&ECBase::ECDynArray<IconFloaty *>::operator[](unsigned int);

// FUNCTION: 0x0063C1D0 ECBase::ECDynArray<ActionBarFloaty* >::operator[]
template __declspec(noinline) ActionBarFloaty *&ECBase::ECDynArray<ActionBarFloaty *>::operator[](unsigned int);

// FUNCTION: 0x0063C200 ECBase::ECDynArray<OffscreenIndicatorFloaty* >::operator[]
template __declspec(noinline) OffscreenIndicatorFloaty *&ECBase::ECDynArray<OffscreenIndicatorFloaty *>::operator[](
    unsigned int);

// FUNCTION: 0x0063C230 ECBase::ECDynArray<DebugWorldSpaceTextFloaty* >::operator[]
template __declspec(noinline) DebugWorldSpaceTextFloaty *&ECBase::ECDynArray<DebugWorldSpaceTextFloaty *>::operator[](
    unsigned int);

// FUNCTION: 0x0063C4B0 ECBase::ECDynArray<unsigned int >::IndexOf
template int ECBase::ECDynArray<unsigned int>::IndexOf(const unsigned int &);
