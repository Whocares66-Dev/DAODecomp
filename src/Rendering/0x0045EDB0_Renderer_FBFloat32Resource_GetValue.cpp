namespace Renderer {
class FBFloat32Resource {
public:
    int pad0[10];
    bool dirty;
    float value;
    int pad30[4];
    int pad40;
    float rampCurrent;
    int pad48[3];
    bool rampActive;
    float GetValue();
};
}

// FUNCTION: 0x0045EDB0
float Renderer::FBFloat32Resource::GetValue()
{
    if (rampActive)
        return rampCurrent;
    return value;
}
