#include "../../include/ECPrivate/MemoryManager.h"

extern int DAT_00BF4624;

// From src/Core/0x004B8D00_ECPrivate_MemoryManager_MemoryManager.cpp
// FUNCTION: 0x004B8D00
ECPrivate::MemoryManager::MemoryManager() : mutex(true, 0)
{
    currentPoolIndex = 0;
    DAT_00BF4624 = -1;
}
