#include "../../include/GFxLoadQueueEntryMT.h"

// From src/ThirdParty_Scaleform/0x0094D3D0_FUN_0094D3D0.cpp
// FUNCTION: 0x0094D3D0
GFxLoadQueueEntryMT::GFxLoadQueueEntryMT(LoadRequest* entry, GFxMovieRoot* movie) throw()
{
    unk4 = 0;
    unk8 = 0;
    root = movie;
    request = entry;
}

// From src/ThirdParty_Scaleform/0x00953A10_FUN_00953A10.cpp
// FUNCTION: 0x00953A10
GFxLoadQueueEntryMT::~GFxLoadQueueEntryMT() throw() {
    EntryData* ptr = unk10;
    if (ptr) {
        ptr->Cleanup();
        GMemory::Free(ptr);
    }
}

// From src/ThirdParty_Scaleform/0x009552A0_FUN_009552A0.cpp
// FUNCTION: 0x009552A0
GFxLoadQueueEntryMT* GFxLoadQueueEntryMT::vfunction1(unsigned char flags)
{
    this->GFxLoadQueueEntryMT::~GFxLoadQueueEntryMT();
    if (flags & 1) {
        GMemory::Free(this);
    }
    return this;
}

