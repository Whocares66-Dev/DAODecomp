// Candidate for 0x0080AD80 GUI::GUIPaperdoll::SetHeadPreset. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
// keeps its own GUIPaperdoll: C3861 'LoadHeadPreset': identifier not found
class GUIPaperdoll {
public:
    void LoadHeadPreset(float preset, bool refresh, bool queue);  // 0x0080AC50
    void SetHeadPreset(float value);
};
}

// FUNCTION: 0x0080AD80
void GUI::GUIPaperdoll::SetHeadPreset(float value)
{
    LoadHeadPreset(value, true, true);
}
