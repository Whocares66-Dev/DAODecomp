// Candidate for 0x0062EA50 Vector3::IsZeroXYZ. Check: python tools/daocheck.py <this file>

class Vector3 {
public:
    float x;
    float y;
    float z;
    int IsZeroXYZ() const;
};

// FUNCTION: 0x0062EA50
int Vector3::IsZeroXYZ() const
{
    if (x == 0.0f && y == 0.0f && z == 0.0f) {
        return 1;
    }
    return 0;
}
