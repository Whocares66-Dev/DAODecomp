// Candidate for 0x00803550 GUI::GUIPaperdoll::SetEyeShape. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x220 / 4];
    float unk220;
    void QueueMorphUpdate();
    void SetEyeShape(float value);
};
}

// FUNCTION: 0x00803550
void GUI::GUIPaperdoll::SetEyeShape(float value)
{
    unk220 = value;
    QueueMorphUpdate();
}
