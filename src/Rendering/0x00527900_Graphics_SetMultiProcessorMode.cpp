class Graphics {
public:
    char pad0[0xb4];
    int unkB4;
    int unkB8;
    int unkBC;
    int unkC0;
    static void SetMultiProcessorMode(bool multiProcessor);
};

extern bool g_multiProcessorMode;
extern Graphics* g_graphics;

// FUNCTION: 0x00527900
void Graphics::SetMultiProcessorMode(bool multiProcessor)
{
    bool m = multiProcessor;
    Graphics* g = g_graphics;
    g_multiProcessorMode = m;
    if (m) {
        g->unkC0 = g->unkB8;
        return;
    }
    g->unkC0 = g->unkB4;
}
