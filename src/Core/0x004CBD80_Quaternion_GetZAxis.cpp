// Candidate for 0x004CBD80 Quaternion::GetZAxis.

class Quaternion {
public:
    float x;
    float y;
    float z;
    float w;
    void GetZAxis(float* out);
};

// FUNCTION: 0x004CBD80
void Quaternion::GetZAxis(float* out)
{
    out[0] = (w * y + z * x) * 2.0;
    out[1] = (z * y - x * w) * 2.0;
    out[2] = 1.0 - (x * x + y * y) * 2.0;
}
