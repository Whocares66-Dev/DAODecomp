#include "ECBase/ECListDirectoryEntry.h"

__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : lastWriteTime(0), fileSize(0), isDirectory(false)
{
}

// FUNCTION: 0x00624CD0 ECBase::ECList<ECFileAccess::DirectoryEntry>::`default constructor closure'
template <unsigned int Count> static void InstantiateDirectoryLists()
{
    ECBase::ECList<ECFileAccess::DirectoryEntry> lists[Count];
}

template void InstantiateDirectoryLists<5>();
