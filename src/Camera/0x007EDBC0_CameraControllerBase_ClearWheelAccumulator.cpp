// Candidate for 0x007EDBC0 CameraControllerBase::ClearWheelAccumulator. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CameraControllerBase {
public:
    char pad0[0x44];
    int wheelNotches;
    void ClearWheelAccumulator();
};

// FUNCTION: 0x007EDBC0
void CameraControllerBase::ClearWheelAccumulator() {
    wheelNotches = 0;
}
