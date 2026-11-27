#include "gfx/GMemory.h"

class GFxLoadQueueEntryMT_LoadMovie {
public:
    ~GFxLoadQueueEntryMT_LoadMovie();
    GFxLoadQueueEntryMT_LoadMovie* vfunction1(unsigned char flags);
};

// Destroys the load movie entry and optionally frees it.
// FUNCTION: 0x009552C0
GFxLoadQueueEntryMT_LoadMovie* GFxLoadQueueEntryMT_LoadMovie::vfunction1(unsigned char flags)
{
    this->GFxLoadQueueEntryMT_LoadMovie::~GFxLoadQueueEntryMT_LoadMovie();
    if (flags & 1) {
        GMemory::Free(this);
    }
    return this;
}
