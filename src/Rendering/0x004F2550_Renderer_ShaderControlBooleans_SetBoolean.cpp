namespace Renderer {
class ShaderControlBooleans {
public:
    void SetBoolean(unsigned int index, bool asFloat, bool value);
private:
    int pad0[5];
    unsigned int values[6];
};
}

// FUNCTION: 0x004F2550
void Renderer::ShaderControlBooleans::SetBoolean(unsigned int index, bool asFloat, bool value)
{
    if (asFloat) {
        float f;
        if (value) {
            f = 1.0f;
        } else {
            f = 0.0f;
        }
        *(float*)&values[index] = f;
        return;
    }
    values[index] = (value != false) ? 1u : 0u;
}
