// UNITY-FRAGMENT of src/ThirdParty_Fesl/FeslCore.cpp
// The core object of the Fesl library is one bulk-build unit: this part is where the exe has
// IntrusiveList::IntrusiveList (0x0041CAF0), between Debug and FeslDate.
#include "Fesl/IntrusiveList.h"

// FUNCTION: 0x0041CAF0
Fesl::IntrusiveList::IntrusiveList() : count(0), head(0), tail(0)
{
}
