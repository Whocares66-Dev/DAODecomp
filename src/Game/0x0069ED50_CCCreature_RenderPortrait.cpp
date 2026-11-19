class PortraitRenderer {
public:
    unsigned char Render(int a, int b, int c);
};

class CCCreature {
public:
    int pad0[0x78C / 4];                // 0x000 - 0x78B
    PortraitRenderer* portraitRenderer; // 0x78C
    unsigned char RenderPortrait();
};

// FUNCTION: 0x0069ED50
unsigned char CCCreature::RenderPortrait()
{
    unsigned char result = 1;
    if (portraitRenderer != 0)
        result = portraitRenderer->Render(0, 1, 1);
    return result;
}
