// Keep VC8's internal wide-string typedef separate from the verified declaration.
#define wstring VC8_wstring
#include <list>
#undef wstring
#include "ECFileAccess/DirectoryEntry.h"

// Merges sorted directory entries from another list.
// FUNCTION: 0x004C9420 std::list<ECFileAccess::DirectoryEntry>::merge
template void std::list<ECFileAccess::DirectoryEntry>::merge(std::list<ECFileAccess::DirectoryEntry>&);
