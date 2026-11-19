class EclipseGame {
public:
    int Get();
};
extern int g_eclipseGame;
// FUNCTION: 0x00401F30
int EclipseGame::Get()
{
    return g_eclipseGame;
}
