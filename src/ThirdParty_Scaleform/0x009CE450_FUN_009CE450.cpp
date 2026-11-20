#include <math.h>

// Converts a normalized 16-bit value raised to exponent into an 8-bit value.
// FUNCTION: 0x009CE450
unsigned char FUN_009CE450(unsigned short value, float exponent)
{
    float normalized = (float)value / 65535.0f;
    float powered = (float)pow(normalized, exponent);
    float scaled = powered * 255.0f + 0.5f;
    return (unsigned char)floor(scaled);
}

