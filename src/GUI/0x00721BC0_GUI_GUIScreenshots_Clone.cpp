// Candidate for 0x00721BC0 GUI::GUIScreenshots::Clone.

namespace GUI {
class GUIScreenshots {
public:
    GUIScreenshots(const GUIScreenshots& other);
    GUIScreenshots* Clone();

    char pad0[0x150];
};
}

// FUNCTION: 0x00721BC0
GUI::GUIScreenshots* GUI::GUIScreenshots::Clone()
{
    return new GUIScreenshots(*this);
}
