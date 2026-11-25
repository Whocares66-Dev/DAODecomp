#include "GUI/GUIDeath.h"

// FUNCTION: 0x0072E460
void* GUI::GUIDeath::Clone()
{
    return new GUIDeath(*this);
}
