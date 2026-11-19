// Candidate for 0x007B8870 GUI::GUIPaperdoll::RefreshSourceCreature. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x58 / 4];
    void* unk58;
    void Refresh(void* creature, bool a, bool b);
    void RefreshSourceCreature();
};
}

// FUNCTION: 0x007B8870
void GUI::GUIPaperdoll::RefreshSourceCreature()
{
    Refresh(unk58, false, false);
}
