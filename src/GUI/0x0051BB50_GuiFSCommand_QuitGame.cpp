// Candidate for 0x0051BB50 GuiFSCommand::QuitGame. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class EclipseGame {
public:
    static EclipseGame* Get();
    void Shutdown();
};

class GuiFSCommand {
public:
    static void QuitGame();
};

// FUNCTION: 0x0051BB50
void GuiFSCommand::QuitGame()
{
    EclipseGame::Get()->Shutdown();
}
