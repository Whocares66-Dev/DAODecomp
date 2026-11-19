class Quaternion {
public:
    float x;
    float y;
    float z;
    float w;
    void Conjugate(Quaternion* __restrict out);
};

// FUNCTION: 0x004CBCB0
void Quaternion::Conjugate(Quaternion* __restrict out)
{
    out->x = -x;
    out->y = -y;
    out->z = -z;
    out->w = w;
}
