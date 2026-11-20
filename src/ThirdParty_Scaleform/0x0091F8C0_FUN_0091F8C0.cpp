#include <string.h>
struct StringHolder { const char* unk0; bool FUN_0091F8C0(const char* other); };
// Compares the string stored at offset 0x0c with another string.
// FUNCTION: 0x0091F8C0
bool StringHolder::FUN_0091F8C0(const char* other) { return strcmp(unk0 + 0xc, other) == 0; }
