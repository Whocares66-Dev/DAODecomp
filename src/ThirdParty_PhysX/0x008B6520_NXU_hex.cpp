// Converts a nibble value (0..15) to its upper-case hex digit.
static char hex(char value);

// FUNCTION: 0x008B6520
static char hex(char value)
{
    if (value < 10)
    {
        value += '0';
        return value;
    }
    value += '7';
    return value;
}

void NXU_hexByte(unsigned char b, char *out)
{
    out[0] = hex(b >> 4);
    out[1] = hex(b & 15);
}
