#include "Resource.h"

// the address library's String: the engine's string helpers, called on an ECString (ToLowerAscii 0x004C3970)
class String {
public:
    ECBase::ECString ToLowerAscii();
};

// FUNCTION: 0x004CEB90
void Resource::SetName(String* n) {
    name = n->ToLowerAscii();
}
