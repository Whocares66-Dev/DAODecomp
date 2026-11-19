// Candidate for 0x0071F8F0 GUI::GUICredits::Clone.

namespace GUI {

class GUICredits {
public:
    GUICredits(const GUICredits& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual ~GUICredits();
    char pad0[0x114 - 0x04];
};

}

// FUNCTION: 0x0071F8F0
void* GUI::GUICredits::Clone()
{
    return new GUICredits(*this);
}
