// Candidate for 0x004CBCE0 Quaternion::GetXAxis.

class Quaternion {
public:
    float x;
    float y;
    float z;
    float w;
    void GetXAxis(float* out);
};

// FUNCTION: 0x004CBCE0
void Quaternion::GetXAxis(float* out)
{
    out[0] = 1.0 - (y * y + z * z) * 2.0;
    out[1] = (w * z + y * x) * 2.0;
    out[2] = (x * z - y * w) * 2.0;
}
