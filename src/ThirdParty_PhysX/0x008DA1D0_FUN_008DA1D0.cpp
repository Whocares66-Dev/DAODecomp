class Vector3 { public: float x,y,z; static float Dot3(const float*, const float*); };
float Vector3::Dot3(const float* a, const float* b)
{ return a[1]*b[1] + a[0]*b[0] + a[2]*b[2]; }
// Finds the active vector with the greatest dot product.
// FUNCTION: 0x008DA1D0
int __cdecl FUN_008DA1D0(const float* vectors, int count, const float* direction, int** active)
{
    int best = -1;
    int i = 0;
    if (count > 0) {
        int* flags = *active;
        int selected = -3;
        int current = 0;
        do {
            if (*flags) {
                if (best == -1 || Vector3::Dot3(vectors + current, direction) > Vector3::Dot3(vectors + selected, direction)) {
                    best = i;
                    selected = current;
                }
            }
            ++i; ++flags; current += 3;
        } while (i < count);
    }
    return best;
}

