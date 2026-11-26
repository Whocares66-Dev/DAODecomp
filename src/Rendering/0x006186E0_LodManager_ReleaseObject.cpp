#include "LodManager.h"

__declspec(noinline) bool LodEntry::IsIdSet() const
{
    return id != ~0u;
}

// FUNCTION: 0x006186E0
void LodManager::ReleaseObject(unsigned int level, unsigned int id)
{
    LodEntry& e = bands[level].entries.FindValue(id);
    if (e.IsIdSet() && (int)--e.count <= 0) {
        bands[level].RemoveObject(id, 0);
    }
}
