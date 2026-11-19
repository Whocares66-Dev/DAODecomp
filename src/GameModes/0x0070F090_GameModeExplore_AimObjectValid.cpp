class CClientExoApp {
public:
    void* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class GameModeExplore {
public:
    bool ValidTarget(void* obj, unsigned int arg);
    bool AimObjectValid(unsigned int id, unsigned int arg);
};

// FUNCTION: 0x0070F090
bool GameModeExplore::AimObjectValid(unsigned int id, unsigned int arg)
{
    return ValidTarget(g_clientExoApp->GetObjectById(id), arg);
}
