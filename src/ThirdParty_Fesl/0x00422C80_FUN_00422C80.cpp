#include <Fesl/Debug.h>

namespace Fesl {

// Disables FESL debug logging (sets enabled flag at +0x3C to false; vftable 0x00AE2F5C, slot 3).
// FUNCTION: 0x00422C80
void Debug::Disable()
{
    enabled = false;
}

}
