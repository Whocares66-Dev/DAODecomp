// Candidate for 0x00401FC0 EclipseGame::ShutdownWorldDatabase.

class WorldDatabase {
public:
    static void DestroyInstance();
};

class EclipseGame {
public:
    bool ShutdownWorldDatabase();
};

// FUNCTION: 0x00401FC0
bool EclipseGame::ShutdownWorldDatabase()
{
    WorldDatabase::DestroyInstance();
    return true;
}
