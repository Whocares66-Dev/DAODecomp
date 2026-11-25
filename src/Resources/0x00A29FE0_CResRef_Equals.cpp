#include <string.h>
#include "CResRef.h"
// FUNCTION: 0x00A29FE0
int CResRef::Equals(void* other) {
 return memcmp(((ResRef*)other)->name, ((ResRef*)this)->name, 0x20) == 0;
}
