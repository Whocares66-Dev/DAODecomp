// Candidate for 0x00752C80 CCItem::GetShowMaterial. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCItem {
public:
    int pad0[0x6E4 / 4];
    int showMaterial;
    bool GetShowMaterial();
};

// FUNCTION: 0x00752C80
bool CCItem::GetShowMaterial()
{
    return showMaterial != 0;
}
