namespace Renderer {
class LightManagerDefault {
public:
    int pad0[0x35];
    int layoutStamp;
    void MarkLayoutChanged();
};
}

// FUNCTION: 0x00461F60
void Renderer::LightManagerDefault::MarkLayoutChanged()
{
    int v = layoutStamp + 1;
    if (v == -1) {
        v = 1;
    }
    layoutStamp = v;
}
