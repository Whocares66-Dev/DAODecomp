#include "CResRef.h"
#include <string.h>
// FUNCTION: 0x00A29FE0
int CResRef::Equals(void* other)
{
 return memcmp(((CResRef*)other)->data[33], data[33], 0x20) == 0;
}
