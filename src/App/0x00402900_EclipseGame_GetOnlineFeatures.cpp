class EclipseGame {
public:
    int* GetOnlineFeatures();
};
extern int g_onlineFeatures;
// FUNCTION: 0x00402900
int* EclipseGame::GetOnlineFeatures()
{
    return &g_onlineFeatures;
}
