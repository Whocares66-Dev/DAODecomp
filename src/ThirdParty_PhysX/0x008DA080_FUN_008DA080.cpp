class Vector3 { public: static float Dot3(const float*, const float*); };
float Vector3::Dot3(const float* a, const float* b) { return a[1]*b[1]+a[0]*b[0]+a[2]*b[2]; }
// Finds the index of the vector with the largest dot product.
// FUNCTION: 0x008DA080
int FUN_008DA080(const float* vectors, int count, const float* direction)
{
    int best = 0;
    int i = 1;
    if (i < count) {
        int bestOffset = 0;
        int offset = 3;
        do {
            if (Vector3::Dot3(vectors + offset, direction) > Vector3::Dot3(vectors + bestOffset, direction)) {
                best = i;
                bestOffset = offset;
            }
            ++i;
            offset += 3;
        } while (i < count);
    }
    return best;
}
