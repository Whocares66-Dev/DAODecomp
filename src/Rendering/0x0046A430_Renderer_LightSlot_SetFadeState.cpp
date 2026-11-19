namespace Renderer {

class LightSlot {
public:
    int pad0[2];
    int fadeState;     // +0x8
    float fadeSeconds; // +0xC

    void SetFadeState(int state);
};

// FUNCTION: 0x0046A430
void LightSlot::SetFadeState(int state)
{
    if ((fadeState == 3 && state == 1) || (fadeState == 1 && state == 3)) {
        fadeState = state;
        fadeSeconds = 0.25 - fadeSeconds;
        return;
    }
    fadeState = state;
    fadeSeconds = 0.0f;
}
}
