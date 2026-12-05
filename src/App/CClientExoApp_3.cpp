// The original translation unit of the object 0x005D44F0..0x005D4840 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CClientExoApp.h"
#include "AddInsManager.h"
#include "EclipseGame.h"
#include "GameModeData.h"
#include "IGUISystem.h"
#include "Resources.h"
#undef CreateFile
#include "SaveGame.h"

// From src/App/0x005D44F0_CClientExoApp_InitializeGUISounds.cpp
// FUNCTION: 0x005D44F0
bool CClientExoApp::InitializeGUISounds()
{
    return guiSystem->vf18();
}

// From src/App/0x005D4500_CClientExoApp_DestroyGUISystem.cpp
// FUNCTION: 0x005D4500
void CClientExoApp::DestroyGUISystem()
{
    if (guiSystem != 0)
    {
        guiSystem->Shutdown();
        if (guiSystem != 0)
        {
            delete guiSystem;
        }
        guiSystem = 0;
    }
}

// FUNCTION: 0x005D4540
int CClientExoApp::DeliverFrame(int, void *, unsigned int, int)
{
    return 1;
}

// FUNCTION: 0x005D4550
ECBase::ECString CClientExoApp::BuildModulePath(const ECBase::ECString &name, unsigned char forWrite)
{
    ECBase::ECString result;
    AddInsManager *mgr = EclipseGame::Get()->GetAddInManager();
    if (mgr->IsModuleAddInEnabled(name) == true)
    {
        bool a, b, flag;
        mgr->FindAddInFolder(name, &a, &b, &flag);
        if (flag)
            result = (L"BUILD_ADDINS:" + name) + L"\\" + L"Module";
        else
            result = (L"ADDINS:" + name) + L"\\" + L"Module";
    }
    else
    {
        if (forWrite)
            result = (L"WRITE_MODULES:" + name);
        else
            result = (L"MODULES:" + name);
    }
    return result;
}

// From src/Resources/0x005D4740_Resources_BuildPackagePath.cpp
// FUNCTION: 0x005D4740
ECBase::ECString __stdcall Resources::BuildPackagePath(const ECBase::ECString &name)
{
    return L"PACKAGES:" + name;
}

// From src/App/0x005D4770_CClientExoApp_NewSaveGame.cpp
// FUNCTION: 0x005D4770
void CClientExoApp::NewSaveGame()
{
    SaveGame *old = saveGame;
    if (old != 0)
    {
        old->~SaveGame();
        ::operator delete(old);
        saveGame = 0;
    }
    SaveGame *sg = new SaveGame();
    saveGame = sg;
    sg->CreateFile();
}

// From src/App/0x005D4810_CClientExoApp_DeleteSaveGame.cpp
// FUNCTION: 0x005D4810
void CClientExoApp::DeleteSaveGame()
{
    SaveGame *sg = saveGame;
    if (sg != 0)
    {
        sg->~SaveGame();
        ::operator delete(sg);
        saveGame = 0;
    }
}

int GameModeData::vf18()
{
    return 0;
}
