#include "CCCreature.h"

// FUNCTION: 0x006A0180
CastRecord* CCCreature::GetCastRecord()
{
    return attackRecords.GetCastRecord();
}
