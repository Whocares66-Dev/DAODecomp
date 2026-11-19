// Candidate for 0x004D4BF0 Vector3::AngleBetweenUnitDegrees. Check: python tools/daocheck.py <this file>

class Vector3 {
public:
    static float AngleBetweenUnit(void* a, void* b);
    static float AngleBetweenUnitDegrees(void* a, void* b);
};

// FUNCTION: 0x004D4BF0
float Vector3::AngleBetweenUnitDegrees(void* a, void* b)
{
    return (float)(AngleBetweenUnit(a, b) * 57.29582595825195);
}
