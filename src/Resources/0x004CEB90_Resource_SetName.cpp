#include "ECBase/ECString.h"
#include "Resource.h"

// the address library's ECBase::ECString: the engine's string helpers, called on an ECString (ToLowerAscii 0x004C3970)

// FUNCTION: 0x004CEB90
void Resource::SetName(ECBase::ECString* n) {
    name = n->ToLowerAscii();
}
