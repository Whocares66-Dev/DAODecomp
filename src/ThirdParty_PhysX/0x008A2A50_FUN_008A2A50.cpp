struct Vec3Like {
    float x, y, z;
    void CopyTo(Vec3Like* out, int unused);
};
// FUNCTION: 0x008A2A50
void Vec3Like::CopyTo(Vec3Like* out, int) {
    out->x = x;
    out->y = y;
    out->z = z;
}
