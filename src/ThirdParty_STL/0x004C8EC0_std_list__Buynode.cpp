#include <list>
#define std DirectoryEntryStd
#include "ECFileAccess/DirectoryEntry.h"  // verified class header (tools/adopt.py)
#undef std

// The element construction helper is compiled separately in the game.
namespace std {
template<> void _Construct(ECFileAccess::DirectoryEntry* destination,
    const ECFileAccess::DirectoryEntry& source);
}

// FUNCTION: 0x004C8EC0 std::list<ECFileAccess::DirectoryEntry>::_Buynode
template std::list<ECFileAccess::DirectoryEntry>::_Nodeptr
std::list<ECFileAccess::DirectoryEntry>::_Buynode(
    std::list<ECFileAccess::DirectoryEntry>::_Nodeptr,
    std::list<ECFileAccess::DirectoryEntry>::_Nodeptr,
    const ECFileAccess::DirectoryEntry&);
