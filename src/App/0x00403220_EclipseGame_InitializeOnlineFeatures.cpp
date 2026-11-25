// Candidate for 0x00403220 EclipseGame::InitializeOnlineFeatures. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class OnlineFeatures {
public:
    static void* GetLocaleLanguageCode();
    bool Initialize(void* arg);
};

#include "EclipseGame.h"


// FUNCTION: 0x00403220
bool EclipseGame::InitializeOnlineFeatures()
{
    return ((OnlineFeatures*)GetOnlineFeatures())->Initialize(OnlineFeatures::GetLocaleLanguageCode());
}
