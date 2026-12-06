#include "PCH/CorePCH.h"
#include "WStringMap.h"

// The library's std::map<std::wstring,unsigned int>::insert:
// PlatformWin32::LoadCursorFile 0x00415740 adds a cursor.
// FUNCTION: 0x004601F0 WStringMap<void *>::Insert
template bool WStringMap<void *>::Insert(const ECBase::ECString &key, void *const &value);
