// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPlayerImpl.h"

// FUNCTION: 0x0094D3D0
GFxLoadQueueEntryMT::GFxLoadQueueEntryMT(GFxLoadQueueEntry *pqueueEntry, GFxMovieRoot *pmovieRoot)
{
    pNext = 0;
    pPrev = 0;
    pMovieRoot = pmovieRoot;
    pQueueEntry = pqueueEntry;
}

// FUNCTION: 0x00953A10
GFxLoadQueueEntryMT::~GFxLoadQueueEntryMT()
{
    delete pQueueEntry;
}

// FUNCTION: 0x009552A0 GFxLoadQueueEntryMT::`scalar deleting destructor'
