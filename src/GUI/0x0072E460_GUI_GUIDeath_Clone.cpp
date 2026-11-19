// Candidate for 0x0072E460 GUI::GUIDeath::Clone.

namespace GUI {

class GUIScene {
public:
    virtual ~GUIScene();
};

class GUIDeath : public GUIScene {
public:
    GUIDeath(const GUIDeath& other);
    virtual ~GUIDeath();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    char pad0[0xf4 - 0x04];
};

}

// FUNCTION: 0x0072E460
void* GUI::GUIDeath::Clone()
{
    return new GUIDeath(*this);
}
