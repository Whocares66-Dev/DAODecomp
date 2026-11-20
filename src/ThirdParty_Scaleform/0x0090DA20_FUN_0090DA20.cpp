#include <string.h>
struct Key { char* value; };
struct FUN_0090DA20_Type { char* value; bool Compare(const Key& other) const; };
// Compares the strings at offset 0xC in the referenced objects.
// FUNCTION: 0x0090DA20
bool FUN_0090DA20_Type::Compare(const Key& other) const {
    return strcmp(value + 12, other.value + 12) == 0;
}
