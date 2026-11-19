// Candidate for 0x005184D0 GuiMovie::IsShown. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class GuiMovie {
public:
    char pad0[0x38];
    int state;
    bool IsShown() const;
};

// FUNCTION: 0x005184D0
bool GuiMovie::IsShown() const {
    return state == 2;
}
