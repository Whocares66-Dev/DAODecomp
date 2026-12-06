#include "PCH/ResourcesPCH.h"
#include "ECFileAccess/DirectoryEntry.h"
#include "ECBase/ECList.h"

// ECList's constructor for the directory-entry list: the head node, the
// fallback entry, the size
// FUNCTION: 0x00408280
template <>
ECBase::ECList<ECFileAccess::DirectoryEntry>::ECList(ECFileAccess::DirectoryEntry fallback) : defaultValue(fallback)
{
}
