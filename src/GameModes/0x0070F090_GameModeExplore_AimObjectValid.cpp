class CClientExoApp {
public:
    void* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

#include <GameModeExplore.h>

// FUNCTION: 0x0070F090
bool GameModeExplore::AimObjectValid(unsigned int id, unsigned int arg)
{
    return ValidTarget(g_clientExoApp->GetObjectById(id), arg);
}
