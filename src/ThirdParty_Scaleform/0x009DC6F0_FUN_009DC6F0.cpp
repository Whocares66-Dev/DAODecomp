extern "C" double __cdecl floor(double);
// Builds three weighted byte lookup tables.
// FUNCTION: 0x009DC6F0
void* __fastcall FUN_009DC6F0(unsigned char* p, void*, float a, float b, float c) {
    float scale = (float)(1.0 / (a + b * 2.0 + c * 2.0));
    a *= scale; b *= scale; c *= scale;
    unsigned i = 0; do {
        
        p[i] = (unsigned char)floor((float)((float)i * a));
        p[i+256] = (unsigned char)floor((float)((float)i * b));
        unsigned char z = (unsigned char)floor((float)((float)i * c));
        ++i; p[i+511] = z;
    } while (i < 256);
    return p;
}




