namespace Renderer {
class LightManagerDefault {
public:
    int pad0[0x36];
    int frameStamp;
    void NextFrame();
};
}

// FUNCTION: 0x00461F80
void Renderer::LightManagerDefault::NextFrame()
{
    int s = frameStamp + 1;
    if (s == -1) {
        s = 1;
    }
    frameStamp = s;
}
