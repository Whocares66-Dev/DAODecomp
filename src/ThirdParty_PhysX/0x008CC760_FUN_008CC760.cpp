struct Vec3 { float x, y, z; };

class FUN_008CC760_owner {
public:
    int pad14[5];
    int count;
    int pad1c[2];
    float* values;
    void Get(Vec3* out, unsigned index);
};

// Returns the indexed three-float value, or zeroes when out of range.
// FUNCTION: 0x008CC760
void FUN_008CC760_owner::Get(Vec3* out, unsigned index) {
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    if (index < (unsigned)(count / 3)) {
        out->x = values[index * 3];
        out->y = values[index * 3 + 1];
        out->z = values[index * 3 + 2];
    }
}
