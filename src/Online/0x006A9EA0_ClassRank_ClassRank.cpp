#include "ClassRank.h"

// ClassRank declares no destructor: the compiler-generated one (no vftable stores, as in the exe) is emitted here.
// FUNCTION: 0x006A9EA0 ClassRank::~ClassRank
void EmitClassRankDestructor(ClassRank* object)
{
    object->ClassRank::~ClassRank();
}
