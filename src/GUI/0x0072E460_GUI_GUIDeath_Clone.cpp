#include "GUI/GUIDeath.h"

// FUNCTION: 0x0072E460
SmartData::SmartObject* GUI::GUIDeath::Clone()
{
    return new GUIDeath(*this);
}
