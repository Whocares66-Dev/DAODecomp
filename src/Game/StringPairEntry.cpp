#include "PCH/GamePCH.h"
#include "StringPairEntry.h"

// FUNCTION: 0x0069F7E0
StringPairEntry &StringPairEntry::operator=(const StringPairEntry &source)
{
    this->kind = source.kind;
    this->first = source.first;
    this->second = source.second;
    return *this;
}
