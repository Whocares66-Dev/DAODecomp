#include "PCH/GUIPCH.h"
#include "GUI/GUISaveLoad.h"
#include "CClientExoApp.h"
#include "SaveLoadProxy.h"

extern CClientExoApp *g_clientExoApp;

// From src/GUI/0x0072DE80_GUI_GUISaveLoad_GUISaveLoad.cpp
// FUNCTION: 0x0072DE80
GUI::GUISaveLoad::GUISaveLoad() : GUIScene(L"SaveLoad", L"SaveLoad", 5, 0, 0)
{
}

// From src/GUI/0x0072DF40_GUI_GUISaveLoad_GUISaveLoad.cpp
// FUNCTION: 0x0072DF40
GUI::GUISaveLoad::~GUISaveLoad()
{
}

// From src/GUI/0x0072DFB0_GUI_GUISaveLoad_Close.cpp
// FUNCTION: 0x0072DFB0
void GUI::GUISaveLoad::Close()
{
    GUI::GUIScene::Close();
    g_clientExoApp->saveLoadProxy->SetMode(0);
}
