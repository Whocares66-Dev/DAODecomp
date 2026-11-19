class Graphics {
public:
    char pad0[0xb4];
    int unkB4;
    int unkB8;
    int unkBC;
    int unkC0;
    static void SelectRenderThreadDriver(bool threaded);
};

extern Graphics* g_graphics;
extern bool g_multiProcessorMode;

// FUNCTION: 0x00527930
void __cdecl Graphics::SelectRenderThreadDriver(bool threaded)
{
    Graphics* g = g_graphics;
    if (threaded && g_multiProcessorMode) {
        g->unkBC = g->unkB8;
        return;
    }
    g->unkBC = g->unkB4;
}
