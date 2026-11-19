// Candidate for 0x00518510 GuiMovie::IsHoldingButton. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class GuiMovie {
public:
    char pad0[0x34];
    int unk34;
    bool IsHoldingButton() const;
};

// FUNCTION: 0x00518510
bool GuiMovie::IsHoldingButton() const {
    return unk34 != 0;
}
