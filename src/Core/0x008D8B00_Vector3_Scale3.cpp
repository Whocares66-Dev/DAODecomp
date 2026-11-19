// Candidate for 0x008D8B00 Vector3::Scale3. Check: python tools/daocheck.py <this file>

class Vector3 {
public:
    float x;
    float y;
    float z;
    static void* Scale3(void* out, const float* v, float s);
};

// FUNCTION: 0x008D8B00
void* Vector3::Scale3(void* out, const float* v, float s)
{
    float* o = (float*)out;
    o[0] = s * v[0];
    o[1] = v[1] * s;
    o[2] = s * v[2];
    return out;
}
