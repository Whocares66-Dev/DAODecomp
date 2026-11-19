// Candidate for 0x0072D970 GUI::GUIGeneralScoreboard::Clone.

namespace GUI {
class GUIScene {
public:
    GUIScene(const GUIScene& other);
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIScene();
    int pad0[0x58 / 4 - 1];
};

class GUIGeneralScoreboard : public GUIScene {
public:
    GUIGeneralScoreboard(const GUIGeneralScoreboard& other);
    int pad1[(0xdc - 0x58) / 4];
    virtual void* Clone();
    virtual ~GUIGeneralScoreboard();
    virtual void Close();
};
}

// FUNCTION: 0x0072D970
void* GUI::GUIGeneralScoreboard::Clone()
{
    return new GUIGeneralScoreboard(*this);
}
