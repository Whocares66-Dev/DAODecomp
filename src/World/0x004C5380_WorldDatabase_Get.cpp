class WorldDatabase {
public:
    int Get();
};
extern int g_worldDatabase;
// FUNCTION: 0x004C5380
int WorldDatabase::Get()
{
    return g_worldDatabase;
}
