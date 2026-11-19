class EclipseGame {
public:
    int* GetAddInManager();
};
extern int g_addInsManager;
// FUNCTION: 0x004028F0
int* EclipseGame::GetAddInManager()
{
    return &g_addInsManager;
}
