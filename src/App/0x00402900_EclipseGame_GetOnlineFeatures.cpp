#include "EclipseGame.h"
extern int g_onlineFeatures;
// FUNCTION: 0x00402900
OnlineFeatures* EclipseGame::GetOnlineFeatures()
{
    return (OnlineFeatures*)(&g_onlineFeatures);
}
