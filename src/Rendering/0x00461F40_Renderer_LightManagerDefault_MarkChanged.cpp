namespace Renderer {
class LightManagerDefault {
public:
    int pad0[0x34];
    int lightsStamp;
    void MarkChanged();
};
}

// FUNCTION: 0x00461F40
void Renderer::LightManagerDefault::MarkChanged()
{
    unsigned v = (unsigned)lightsStamp;
    if (v < 0xFFFFFFFFu) {
        lightsStamp = (int)(v + 1);
    } else {
        lightsStamp = 1;
    }
}
