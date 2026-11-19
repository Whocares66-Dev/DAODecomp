// Candidate for 0x00711680 GameModeExplore::UseAbility. Check: python tools/daocheck.py <this file>

class Orders {
public:
    void UseAbility(int a, int b, int c, int d, int e);
};

class ExoAppSubsystem {
public:
    char pad0[0xac];
    Orders* orders;
};

class ClientExoApp {
public:
    char pad0[0x114];
    ExoAppSubsystem* subsystem;
};

extern ClientExoApp* g_clientExoApp;

class GameModeExplore {
public:
    void EndTargeting();
    void UseAbility(int a, int b, int c, int d, int e);
};

// FUNCTION: 0x00711680
void GameModeExplore::UseAbility(int a, int b, int c, int d, int e)
{
    g_clientExoApp->subsystem->orders->UseAbility(a, b, c, d, e);
    EndTargeting();
}
