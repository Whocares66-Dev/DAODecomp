class WorldDatabase {
public:
    void Reset(bool recreatePools);
    static void DestroyInstance();
};

extern WorldDatabase* g_worldDatabase;

// FUNCTION: 0x004C5360
void WorldDatabase::DestroyInstance()
{
    if (g_worldDatabase != 0) {
        g_worldDatabase->Reset(false);
        g_worldDatabase = 0;
    }
}
