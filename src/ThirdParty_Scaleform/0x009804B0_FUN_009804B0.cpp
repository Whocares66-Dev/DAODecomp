#include <string.h>
struct FUN_009804B0Receiver {
    char pad0[0x14];
    int FUN_009803E0(const char* text, unsigned length);
    int FUN_009804B0(const char* text);
};
// Returns the inline buffer for null input, otherwise processes the input string.
// FUNCTION: 0x009804B0
int FUN_009804B0Receiver::FUN_009804B0(const char* text)
{
    if (!text) return (int)this + 0x14;
    return FUN_009803E0(text, strlen(text));
}
