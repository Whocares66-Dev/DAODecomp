// Candidate for 0x004CBD30 Quaternion::GetYAxis.

class Quaternion {
public:
    float x;
    float y;
    float z;
    float w;
    void GetYAxis(float* out);
};

// FUNCTION: 0x004CBD30
void Quaternion::GetYAxis(float* out)
{
    out[0] = (x * y - w * z) * 2.0;
    out[1] = 1.0 - (x * x + z * z) * 2.0;
    out[2] = (z * y + x * w) * 2.0;
}
