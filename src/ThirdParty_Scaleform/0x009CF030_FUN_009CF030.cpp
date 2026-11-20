unsigned char FUN_009CE450(unsigned short value, float exponent);

// Interpolates two 16-bit-per-channel colors into an 8-bit-per-channel one (gamma applied to RGB).
// FUNCTION: 0x009CF030
unsigned char* FUN_009CF030(unsigned char* __restrict out, unsigned short* a, unsigned short* b, int num, unsigned int den, float exponent)
{
    unsigned char r = FUN_009CE450((unsigned short)((b[0] - a[0]) * num / (int)den + a[0]), exponent);
    out[2] = r;
    unsigned char g = FUN_009CE450((unsigned short)((b[1] - a[1]) * num / (int)den + a[1]), exponent);
    out[1] = g;
    unsigned char bl = FUN_009CE450((unsigned short)((b[2] - a[2]) * num / (int)den + a[2]), exponent);
    out[0] = bl;
    out[3] = (unsigned char)((b[3] - a[3]) * num / (int)((den << 8) | den)) + (unsigned char)a[3];
    return out;
}
