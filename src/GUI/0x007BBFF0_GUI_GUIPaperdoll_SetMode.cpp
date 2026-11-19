// Candidate for 0x007BBFF0 GUI::GUIPaperdoll::SetMode. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x140 / 4];
    int unk140;
    void Setup();
    void SetMode(int mode);
};
}

// FUNCTION: 0x007BBFF0
void GUI::GUIPaperdoll::SetMode(int mode)
{
    unk140 = mode;
    Setup();
}
