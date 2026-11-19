// Candidate for 0x00401FA0 EclipseGame::ShutdownStart. Check: python tools/daocheck.py <this file>

class GraphicsDevice {
public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unkC();
    virtual bool unk10();
};

extern GraphicsDevice* g_graphics;

class EclipseGame {
public:
    bool ShutdownStart();
};

// FUNCTION: 0x00401FA0
bool EclipseGame::ShutdownStart()
{
    return g_graphics->unk10();
}
