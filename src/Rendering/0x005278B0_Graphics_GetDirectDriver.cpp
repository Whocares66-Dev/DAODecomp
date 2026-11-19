// Candidate for 0x005278B0 Graphics::GetDirectDriver. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct Graphics {
    int pad0[0xb4 / 4];
    void* unkB4;

    static void* GetDirectDriver(void);
};

extern Graphics* g_graphics;

// FUNCTION: 0x005278B0
void* Graphics::GetDirectDriver(void)
{
    return g_graphics->unkB4;
}
