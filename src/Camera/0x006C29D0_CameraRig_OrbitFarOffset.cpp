// Candidate for 0x006C29D0 CameraRig::OrbitFarOffset.

class CameraRig {
public:
    int pad0[6];
    float measuredYaw;
    int pad1[12];
    float orbitFarRadius;
    float pitchKept;
    void* OrbitFarOffset(void* out);
};

// FUNCTION: 0x006C29D0
void* CameraRig::OrbitFarOffset(void* __restrict out)
{
    float* o = (float*)out;
    o[0] = this->orbitFarRadius;
    o[1] = this->measuredYaw;
    o[2] = this->pitchKept;
    return out;
}
