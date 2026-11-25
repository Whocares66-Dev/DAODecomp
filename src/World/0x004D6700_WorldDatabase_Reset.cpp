#include "WorldDatabase.h"
namespace ECMemory {
}

// FUNCTION: 0x004D6700
void WorldDatabase::Reset(bool recreatePools)
{
    DeleteAllObjects();
    if (idPoolGroup0 != 0) {
        ::operator delete(idPoolGroup0);
        idPoolGroup0 = 0;
    }
    if (idPoolGroup1 != 0) {
        ::operator delete(idPoolGroup1);
        idPoolGroup1 = 0;
    }
    if (idPoolGroup2 != 0) {
        ::operator delete(idPoolGroup2);
        idPoolGroup2 = 0;
    }
    if (recreatePools) {
        CreateIdPools();
    }
}
