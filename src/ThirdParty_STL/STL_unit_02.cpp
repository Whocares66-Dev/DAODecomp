#include <utility>
#include "ECBase/ECList.h"

template __declspec(noinline) std::pair<std::list<void *>::iterator, bool>::pair();
// Erases the stored iterator and reports whether its successor is not the end.
// From src/ThirdParty_STL/0x0062ABC0_std_map_erase.cpp
// FUNCTION: 0x0062ABC0 ECBase::ECList<void*>::erase
template ECBase::ECList<void *>::Cursor ECBase::ECList<void *>::erase(Cursor *);
