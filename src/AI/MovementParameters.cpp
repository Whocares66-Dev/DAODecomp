#include "../../include/MovementParameters.h"

namespace ECMemory {
void operator_delete(void* p);
}

// From src/AI/0x00A62590_MovementParameters_MovementParameters.cpp
// FUNCTION: 0x00A62590
MovementParameters::~MovementParameters()
{
    if (stampRecord != 0) {
        ECMemory::operator_delete(stampRecord);
        stampRecord = 0;
    }
}

// From src/AI/0x00A62830_MovementParameters_MovementParameters.cpp
// FUNCTION: 0x00A62830
MovementParameters::MovementParameters()
    : moverId(-1), radius(0.0f), height(0.5f), modelLodLevel(-1),
      stampAreaId(-1), stampedRadius(0.0f)
{
    stamped = false;
    stampRecord = 0;
    stampRecordSize = 0;
    ghost = false;
    soft = false;
}
