// Candidate for 0x005278F0 Graphics::GetSubmitDriver. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct Graphics {
    char pad0[0xc0];
    void* submitDriver;

    static void* GetSubmitDriver();
};

extern Graphics* g_graphics;

// FUNCTION: 0x005278F0
void* Graphics::GetSubmitDriver()
{
    return g_graphics->submitDriver;
}
