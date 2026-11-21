#include <string.h>
extern const double DAT_00B50E74;
// Compares an eight-byte value against a constant.
// FUNCTION: 0x009B2AB0
bool FUN_009B2AB0(double value) {
    return memcmp(&value, &DAT_00B50E74, 8) == 0;
}
