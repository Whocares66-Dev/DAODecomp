#include "GUI/ScaleformTokenObserver.h"

// FUNCTION: 0x005191E0
bool GuiMovie::HasTokenObserverWithID(unsigned int id) {
    return observersById.entries.find(id) != observersById.entries.end();
}
