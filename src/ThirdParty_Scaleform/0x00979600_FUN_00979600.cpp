struct VecLike {
    unsigned a, b, c, d;
    float x, y, z, w, q, r;
    VecLike& FUN_00979600(const VecLike& other);
};
// Copies ten components from another value.
// FUNCTION: 0x00979600
VecLike& VecLike::FUN_00979600(const VecLike& other)
{
    a = other.a; b = other.b; c = other.c; d = other.d;
    float y0 = other.y, z0 = other.z, w0 = other.w;
    x = other.x; y = y0; z = z0; w = w0;
    float r0 = other.r;
    q = other.q; r = r0;
    return *this;
}


