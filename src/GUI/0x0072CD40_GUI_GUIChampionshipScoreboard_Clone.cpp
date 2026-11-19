namespace GUI {
class GUIScene {
public:
    char pad0[0x9c];
};

class GUIChampionshipScoreboard : public GUIScene {
public:
    GUIChampionshipScoreboard(const GUIChampionshipScoreboard& other);
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual ~GUIChampionshipScoreboard();
    char pad1[0xd8 - 0x9c];
};
}

// FUNCTION: 0x0072CD40
void* GUI::GUIChampionshipScoreboard::Clone()
{
    return new GUIChampionshipScoreboard(*this);
}
