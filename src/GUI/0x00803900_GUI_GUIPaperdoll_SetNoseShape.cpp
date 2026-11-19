// Candidate for 0x00803900 GUI::GUIPaperdoll::SetNoseShape. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x270 / 4];
    float noseShape;
    void QueueMorphUpdate();
    void SetNoseShape(float value);
};
}

// FUNCTION: 0x00803900
void GUI::GUIPaperdoll::SetNoseShape(float value)
{
    noseShape = value;
    QueueMorphUpdate();
}
