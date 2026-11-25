#include "ClientAIMaster.h"

// FUNCTION: 0x00649C80
void ClientAIMaster::FlushDeferredRemovals()
{
    for (unsigned i = 0; i < deferredRemovals.InlineSize(); ++i) {
        objectIds.ListRemoveValue(&deferredRemovals[i]);
    }
    deferredRemovals.Clear(false);
}
