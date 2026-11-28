#include <ClassRank.h>

// From src/Online/0x006A9D20_ClassRank_ClassRank.cpp
// FUNCTION: 0x006A9D20
ClassRank::ClassRank() : classId(0u), rank(0u)
{
    AddNamedMember(L"ClassID", &classId);
    AddNamedMember(L"Rank", &rank);
}

// From src/Online/0x006A9EA0_ClassRank_ClassRank.cpp
// FUNCTION: 0x006A9EA0 ClassRank::~ClassRank
void EmitClassRankDestructor(ClassRank *object)
{
    object->ClassRank::~ClassRank();
}
