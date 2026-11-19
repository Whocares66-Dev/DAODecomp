// Candidate for 0x007EDB60 CameraControllerBase::AddWheelZoomIn. Check: python tools/daocheck.py <this file>

class Input {
public:
    static Input* Get();
    bool IsDown(int* code);
};

class CameraControllerBase {
public:
    char pad0[0x44];
    int wheelNotches;
    void AddWheelZoomIn();
};

// FUNCTION: 0x007EDB60
void CameraControllerBase::AddWheelZoomIn() {
    int code = 0x17;
    if (!Input::Get()->IsDown(&code)) {
        wheelNotches++;
    }
}
