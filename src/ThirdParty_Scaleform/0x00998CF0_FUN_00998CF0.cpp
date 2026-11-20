// Candidate for 0x00998CF0 FUN_00998CF0. Check: python tools/daocheck.py <this file>
// Copies four floats from src into this and stores a 16-bit value after them.

struct Vec4Short {
    float x;
    float y;
    float z;
    float w;
    unsigned short s;

    void Set(const Vec4Short* src, unsigned short v);
};

// FUNCTION: 0x00998CF0
void Vec4Short::Set(const Vec4Short* src, unsigned short v)
{
    float fy = src->y;
    float fz = src->z;
    float fw = src->w;
    x = src->x;
    s = v;
    y = fy;
    z = fz;
    w = fw;
}
