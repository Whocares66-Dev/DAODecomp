#include "ECBase/ECHashMap.h"
#include "ECBase/ECString.h"
#include "ECBase/ECStringHashParams.h"
#include "Resource.h"
#include <hash_map>
#include <utility>
#include "ECBase/ECList.h"
typedef ECBase::ECString *Key;
typedef ECBase::ECHashMap<Key, Resource *, ECBase::ECHashParams<Key> > ResourceHashMap;
typedef ResourceHashMap::Cursor Result;
// Engine iterator wrapper: the cursor pairs a checked STL iterator with
// validity.
// From src/ThirdParty_STL/0x004D0B30_stdext_hash_map_erase_iterator.cpp
// FUNCTION: 0x004D0B30 ECBase::ECHashMap::erase
template Result ResourceHashMap::erase(Result *);

template __declspec(noinline) std::pair<std::list<void *>::iterator, bool>::pair();
// Erases the stored iterator and reports whether its successor is not the end.
// From src/ThirdParty_STL/0x0062ABC0_std_map_erase.cpp
// FUNCTION: 0x0062ABC0 ECBase::ECList<void*>::erase
template ECBase::ECList<void *>::Cursor ECBase::ECList<void *>::erase(Cursor *);
