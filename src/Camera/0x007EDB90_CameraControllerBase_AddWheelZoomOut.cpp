class Input;

class Input {
public:
    static Input* Get();
    bool IsDown(int* key);
};

class CameraControllerBase {
public:
    char pad0[0x44];
    int wheelNotches;
    void AddWheelZoomOut();
};

// FUNCTION: 0x007EDB90
void CameraControllerBase::AddWheelZoomOut() {
    int key = 0x17;
    if (!Input::Get()->IsDown(&key)) {
        wheelNotches = wheelNotches - 1;
    }
}
