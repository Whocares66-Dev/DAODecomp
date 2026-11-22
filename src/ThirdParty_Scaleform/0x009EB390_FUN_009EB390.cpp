float FUN_009EB050(short*, short*, short*);

__forceinline void blend(short* p, short* a, short* b) {
    float t = FUN_009EB050(p,a,b);
    unsigned x = *(unsigned*)(a+2), y = *(unsigned*)(b+2);
    float blue = (float)(x & 255);
    float green = (float)((x >> 8) & 255);
    float red = (float)((x >> 16) & 255);
    unsigned r = (unsigned)(float)(red + t * ((float)((y >> 16) & 255) - red));
    unsigned g = (unsigned)(float)(green + t * ((float)((y >> 8) & 255) - green));
    unsigned bl = (unsigned)(float)(blue + t * ((float)(y & 255) - blue));
    *(unsigned*)(p+2) |= ((r << 8 | g) << 8 | bl);
}
// Interpolates packed color components at clipped vertices.
// FUNCTION: 0x009EB390
void FUN_009EB390(short* a, short* b, short* c, unsigned x, unsigned y, unsigned z) {
    if (x & 0xc0000000) {
        if (y & 0xc0000000) {
            if (!(z & 0xc0000000)) {
                *(unsigned*)(a+2) |= *(unsigned*)(c+2) & 0xffffff;
                *(unsigned*)(b+2) |= *(unsigned*)(c+2) & 0xffffff;
            }
        } else if (z & 0xc0000000) {
            *(unsigned*)(a+2) |= *(unsigned*)(b+2) & 0xffffff;
            *(unsigned*)(c+2) |= *(unsigned*)(b+2) & 0xffffff;
        } else blend(a,b,c);
    } else if (y & 0xc0000000) {
        if (z & 0xc0000000) {
            *(unsigned*)(b+2) |= *(unsigned*)(a+2) & 0xffffff;
            *(unsigned*)(c+2) |= *(unsigned*)(a+2) & 0xffffff;
        } else blend(b,a,c);
    } else if (z & 0xc0000000) blend(c,a,b);
}

