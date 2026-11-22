float FUN_009EB050(short*, short*, short*);
struct Vertex { short x, y; unsigned color; };
// Interpolates vertex colors for clipped vertices.
__forceinline void interpolate(Vertex* out, Vertex* a, Vertex* b) {
    unsigned ac = a->color, bc = b->color;
    if (ac == bc) { out->color = ac; return; }
    float t = FUN_009EB050((short*)out, (short*)a, (short*)b);
    float a0 = (float)(unsigned char)ac;
    float a1 = (float)((unsigned char*)&a->color)[1];
    float a2 = (float)((unsigned char*)&a->color)[2];
    float a3 = (float)((unsigned char*)&a->color)[3];
    unsigned c3 = (unsigned)(float)(a3 + t * ((float)((unsigned char*)&b->color)[3] - a3));
    unsigned c2 = (unsigned)(float)(a2 + t * ((float)((unsigned char*)&b->color)[2] - a2));
    unsigned c1 = (unsigned)(float)(a1 + t * ((float)((unsigned char*)&b->color)[1] - a1));
    unsigned c0 = (unsigned)(float)(a0 + t * ((float)(unsigned char)bc - a0));
    out->color = (((c3 << 8) | c2) << 8 | c1) << 8 | c0;
}
__forceinline void interpolateShared(Vertex* out, Vertex* a, Vertex* b, unsigned& bc) {
    unsigned ac = a->color; bc = b->color;
    if (ac == bc) { out->color = ac; return; }
    float t = FUN_009EB050((short*)out, (short*)a, (short*)b);
    float a0 = (float)(unsigned char)ac;
    float a1 = (float)((unsigned char*)&a->color)[1];
    float a2 = (float)((unsigned char*)&a->color)[2];
    float a3 = (float)((unsigned char*)&a->color)[3];
    unsigned c3 = (unsigned)(float)(a3 + t * ((float)((unsigned char*)&b->color)[3] - a3));
    unsigned c2 = (unsigned)(float)(a2 + t * ((float)((unsigned char*)&b->color)[2] - a2));
    unsigned c1 = (unsigned)(float)(a1 + t * ((float)((unsigned char*)&b->color)[1] - a1));
    unsigned c0 = (unsigned)(float)(a0 + t * ((float)(unsigned char)bc - a0));
    out->color = (((c3 << 8) | c2) << 8 | c1) << 8 | c0;
}
// FUNCTION: 0x009EB820
void FUN_009EB820(Vertex* a, Vertex* b, Vertex* c, unsigned x, unsigned y, unsigned z) {
    unsigned cachedColor;
    if (x & 0xc0000000) {
        if (y & 0xc0000000) {
            if (!(z & 0xc0000000)) { a->color = c->color; b->color = c->color; }
        } else if (z & 0xc0000000) { a->color = b->color; c->color = b->color; }
        else interpolateShared(a,b,c,cachedColor);
    } else if (y & 0xc0000000) {
        if (z & 0xc0000000) { b->color = a->color; c->color = a->color; }
        else interpolateShared(b,a,c,cachedColor);
    } else if (z & 0xc0000000) interpolate(c,a,b);
}

