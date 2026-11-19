class CClientExoApp {
public:
    void* GetCreatureById(int id);
};

extern CClientExoApp* g_clientExoApp;

class GameModeExplore {
public:
    int GetAimTargetType();
    int GetHostileTargetOfCreature(void* creature);
    int GetHostileTargetOfCreatureId(int id);
    int pad0[16];
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
};

// FUNCTION: 0x00710B60
int GameModeExplore::GetHostileTargetOfCreatureId(int id)
{
    void* creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0) {
        return GetHostileTargetOfCreature(creature);
    }
    return -1;
}
