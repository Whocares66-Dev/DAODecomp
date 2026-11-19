// Candidate for 0x005249F0 GUI::GUISystem::Clone.

namespace GUI {

class GUISystem {
public:
    GUISystem(const GUISystem& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    char pad0[0x134 - 0x04];
};

}

// FUNCTION: 0x005249F0
void* GUI::GUISystem::Clone()
{
    return new GUISystem(*this);
}
