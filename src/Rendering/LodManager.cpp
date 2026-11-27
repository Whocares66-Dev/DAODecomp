#include "LodManager.h"
#include <vector>
#include "ILodRecycler.h"
#include "LodBand.h"

extern char g_modelLodOrder;

__declspec(noinline) bool LodEntry::IsIdSet() const
{
    return id != ~0u;
}

inline ILodRecycler::~ILodRecycler() {}

// FUNCTION: 0x00617020
char* LodManager::LevelOrderRow(int row)
{
    if (row == -1) {
        row = 0;
    }
    return &g_modelLodOrder + row * 0x10;
}

// FUNCTION: 0x006186E0
void LodManager::ReleaseObject(unsigned int level, unsigned int id)
{
    LodEntry& e = bands[level].entries.FindValue(id);
    if (e.IsIdSet() && (int)--e.count <= 0) {
        bands[level].RemoveObject(id, 0);
    }
}

// FUNCTION: 0x00618A00
LodManager::~LodManager()
{
}
