// Candidate for 0x0046BB80 Renderer::LightState::SetSun.

namespace Renderer {
struct Vec4 { float x, y, z, w; };
class LightState {
public:
    char pad0[0x60];
    Vec4 lightParams[2];
    void SetSun(float* direction, float* colour);
};
}

// FUNCTION: 0x0046BB80
void Renderer::LightState::SetSun(float* direction, float* colour)
{
    lightParams[0].x = direction[0];
    lightParams[0].y = direction[1];
    lightParams[0].z = direction[2];
    lightParams[0].w = direction[3];
    lightParams[1].x = colour[0];
    lightParams[1].y = colour[1];
    lightParams[1].z = colour[2];
    lightParams[1].w = colour[3];
}
