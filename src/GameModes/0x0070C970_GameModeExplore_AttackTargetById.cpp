// Candidate for 0x0070C970 GameModeExplore::AttackTargetById.

class CClientExoApp {
public:
    void* GetCreatureById(int id);
};

extern CClientExoApp* g_clientExoApp;

class GameModeExplore {
public:
    int AttackTargetById(int id);
    int AttackTarget(void* creature);
    int pad0[16];
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
};

// FUNCTION: 0x0070C970
int GameModeExplore::AttackTargetById(int id)
{
    void* creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0) {
        return AttackTarget(creature);
    }
    return -1;
}
