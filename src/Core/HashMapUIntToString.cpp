#include "PCH/CorePCH.h"
#include "HashMapUIntToString.h"

// FUNCTION: 0x00412E20
unsigned char HashMapUIntToString::TryInsert(unsigned int *key, const ECBase::ECString &text)
{
    return insert(value_type(*key, text)).second;
}
