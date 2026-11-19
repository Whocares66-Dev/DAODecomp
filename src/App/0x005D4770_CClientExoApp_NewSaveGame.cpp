// Candidate for 0x005D4770 CClientExoApp::NewSaveGame. Check: python tools/daocheck.py <this file>

class SaveGame {
public:
    char pad0[0x38];
    SaveGame();
    ~SaveGame();
    void CreateFile();
};

class ECMemory {
public:
    static void operator_delete(void* p);
};

class CClientExoApp {
public:
    char pad0[0x14C];
    SaveGame* saveGame;
    void NewSaveGame();
};

// FUNCTION: 0x005D4770
void CClientExoApp::NewSaveGame()
{
    SaveGame* old = saveGame;
    if (old != 0) {
        old->~SaveGame();
        ECMemory::operator_delete(old);
        saveGame = 0;
    }
    SaveGame* sg = new SaveGame();
    saveGame = sg;
    sg->CreateFile();
}
