class PortraitRenderer {
public:
    ~PortraitRenderer();
};

class CCCreature {
public:
    int pad0[0x78C / 4];
    PortraitRenderer* portraitRenderer;
    bool ReleasePortrait();
};

// FUNCTION: 0x0069F470
bool CCCreature::ReleasePortrait()
{
    if (portraitRenderer != 0)
    {
        delete portraitRenderer;
        portraitRenderer = 0;
    }
    return true;
}
