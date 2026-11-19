namespace Renderer {

class LightState {
public:
    static float s_fadeRate;
};

class LightSlot {
public:
    int pad0[2];
    int fadeState;     // +0x8
    float fadeSeconds; // +0xC

    float Weight();
};

// FUNCTION: 0x0046A470
float LightSlot::Weight()
{
    switch (fadeState) {
    case 1: {
        double v = fadeSeconds * LightState::s_fadeRate;
        double r;
        if (v < 1.0) {
            r = v;
        } else {
            r = 1.0;
        }
        return (float)r;
    }
    case 2:
        return 1.0f;
    case 3: {
        double v = fadeSeconds * LightState::s_fadeRate;
        if (!(v < 1.0)) {
            v = 1.0;
        }
        return (float)(1.0 - v);
    }
    }
    return 0.0f;
}
}
