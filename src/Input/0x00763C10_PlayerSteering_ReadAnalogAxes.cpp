class Input {
public:
    static Input* Get();
    bool IsDown(int* key);
    float FloatValue(int* key);
};

struct __declspec(align(16)) V4 { float x, y, z, w; };

class PlayerSteering {
public:
    static float* __stdcall ReadAnalogAxes(float* out);
};

// FUNCTION: 0x00763C10
float* __stdcall PlayerSteering::ReadAnalogAxes(float* out)
{
    V4 v;
    v.x = 0.0f; v.y = 0.0f; v.z = 0.0f;
    out[0] = v.x;
    out[1] = v.y;
    out[2] = v.z;
    int key = 0x39;
    if (!Input::Get()->IsDown(&key)) {
        key = 0;
        out[0] = Input::Get()->FloatValue(&key);
        key = 1;
        out[1] = Input::Get()->FloatValue(&key);
    }
    return out;
}
