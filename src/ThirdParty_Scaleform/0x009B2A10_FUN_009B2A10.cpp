#include <string.h>
extern double DAT_00B50E7C;
// Compares the argument's eight bytes with the stored value.
// FUNCTION: 0x009B2A10
bool FUN_009B2A10(double value) { return memcmp(&value, &DAT_00B50E7C, 8) == 0; }
