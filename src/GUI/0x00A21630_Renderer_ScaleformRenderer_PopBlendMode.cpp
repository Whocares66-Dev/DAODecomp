class GArrayDataBase {
public:
    int* data;
    int count;
    void Resize(unsigned int newSize);
};

namespace Renderer {

class ScaleformRenderer {
public:
    int pad0[0x2F8 / 4];
    int currentBlendMode;        // 0x2F8
    GArrayDataBase blendStack;   // 0x2FC
    void ApplyBlendMode(int mode);
    void PopBlendMode();
};

}

// FUNCTION: 0x00A21630
void Renderer::ScaleformRenderer::PopBlendMode()
{
    if (blendStack.count != 0) {
        int mode = 0;
        int i = blendStack.count - 1;
        if (i >= 0) {
            do {
                if (blendStack.data[i] > 2) {
                    mode = blendStack.data[i];
                    break;
                }
                --i;
            } while (i >= 0);
        }
        GArrayDataBase* s = &blendStack;
        s->Resize((unsigned int)(*(volatile int*)&s->count) - 1u);
        if (mode != currentBlendMode) {
            currentBlendMode = mode;
            ApplyBlendMode(mode);
        }
    }
}
