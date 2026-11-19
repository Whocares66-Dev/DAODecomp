// Candidate for 0x0072F030 GUI::GUIMap::SetBrushScale. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIMap {
public:
    int pad0[0x31];
    float brushScale;
    void SetBrushScale(float scale);
};
}

// FUNCTION: 0x0072F030
void GUI::GUIMap::SetBrushScale(float scale)
{
    brushScale = scale;
}
