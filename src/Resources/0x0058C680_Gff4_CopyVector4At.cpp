namespace Gff4 {
struct V4 { int x, y, z, w; };
void* CopyVector4At(void* out, unsigned char* base, int offset);
}

// FUNCTION: 0x0058C680
void* Gff4::CopyVector4At(void* out, unsigned char* base, int offset)
{
    V4* d = (V4*)out;
    V4* s = (V4*)(base + offset);
    d->x = s->x;
    d->y = s->y;
    int z = s->z;
    int w = s->w;
    d->w = w;
    d->z = z;
    return out;
}
