#include <Fesl/Debug.h>

namespace Fesl {

// Enables FESL debug logging (sets enabled flag at +0x3C to true; vftable 0x00AE2F5C, slot 2).
// FUNCTION: 0x00422C70
void Debug::Enable()
{
    enabled = true;
}

}
