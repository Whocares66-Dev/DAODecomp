// Candidate for 0x005D4810 CClientExoApp::DeleteSaveGame. Check: python tools/daocheck.py <this file>

class SaveGame {
public:
    ~SaveGame();
};

class ECMemory {
public:
    static void operator_delete(void* p);
};

class CClientExoApp {
public:
    char pad0[0x14C];
    SaveGame* saveGame;
    void DeleteSaveGame();
};

// FUNCTION: 0x005D4810
void CClientExoApp::DeleteSaveGame()
{
    SaveGame* sg = saveGame;
    if (sg != 0) {
        sg->~SaveGame();
        ECMemory::operator_delete(sg);
        saveGame = 0;
    }
}
