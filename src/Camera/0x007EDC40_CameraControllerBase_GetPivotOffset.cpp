// Candidate for 0x007EDC40 CameraControllerBase::GetPivotOffset. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CameraControllerBase {
public:
    char pad0[0x2C];
    float targetHeight;
    void GetPivotOffset(float* out);
};

// FUNCTION: 0x007EDC40
void CameraControllerBase::GetPivotOffset(float* out) {
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = targetHeight;
}
