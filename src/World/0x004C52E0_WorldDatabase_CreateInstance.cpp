namespace Stub {
void NoOp();
}

class WorldDatabase {
public:
    WorldDatabase();
    static void* CreateInstance();
private:
    char pad0[0x3c];
};

extern WorldDatabase* g_worldDatabase;

// FUNCTION: 0x004C52E0
void* WorldDatabase::CreateInstance()
{
    Stub::NoOp();
    return g_worldDatabase = new WorldDatabase();
}
