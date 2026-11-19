// Candidate for 0x00510900 GuiMovieSet::LayerLess. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct GuiMovie {
    char pad0[0x2c];
    int layer;
};

class GuiMovieSet {
public:
    static bool __stdcall LayerLess(GuiMovie* a, GuiMovie* b);
};

// FUNCTION: 0x00510900
bool __stdcall GuiMovieSet::LayerLess(GuiMovie* a, GuiMovie* b)
{
    return a->layer < b->layer;
}
