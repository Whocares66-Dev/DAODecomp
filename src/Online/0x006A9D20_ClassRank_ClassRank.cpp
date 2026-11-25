#include "ClassRank.h"

// FUNCTION: 0x006A9D20
ClassRank::ClassRank() : classId(0u), rank(0u)
{
    AddNamedMember(L"ClassID", &classId);
    AddNamedMember(L"Rank", &rank);
}
