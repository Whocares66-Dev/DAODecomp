#include "PCH/GUIPCH.h"
#include "GUI/GUISaveLoad.h"
#include "CClientExoApp.h"
#include "SaveLoadProxy.h"

// FUNCTION: 0x0072DE80
GUI::GUISaveLoad::GUISaveLoad() : GUIScene(L"SaveLoad", L"SaveLoad", 5, 0, 0)
{
}

// FUNCTION: 0x0072DF40
GUI::GUISaveLoad::~GUISaveLoad()
{
}

// FUNCTION: 0x0072DF60 [thunk]:GUI::GUISaveLoad::`vector deleting destructor'

// FUNCTION: 0x0072DF70 [thunk]:GUI::GUISaveLoad::`vector deleting destructor'

// FUNCTION: 0x0072DF80 [thunk]:GUI::GUISaveLoad::`vector deleting destructor'

// FUNCTION: 0x0072DF90 GUI::GUISaveLoad::`scalar deleting destructor'

// FUNCTION: 0x0072DFB0
void GUI::GUISaveLoad::Close()
{
    GUI::GUIScene::Close();
    g_clientExoApp->saveLoadProxy->SetMode(0);
}
