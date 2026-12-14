#include "PCH/GUIPCH.h"
#include "GUI/GUICharacterRecord.h"
#include "GUI/GUIPaperdoll.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/ScaleformManager.h"
#include "AIMaster.h"
#include "CClientExoApp.h"
#include "CCModule.h"
#include "CScriptEvent.h"
#include "SmartData/TokenManager.h"
#include "Game/ScriptConstants.h"

extern GUI::ScaleformManager *g_scaleformManager;

Messages::ClassInfo GUI::GUICharacterRecord::s_classInfo = {-1, 0};

typedef SmartData::Attribute<unsigned int, ObjectIDMemberLookup> SelectedCharAttribute;

// FUNCTION: 0x0073BF30
void GUI::GUICharacterRecord::Close()
{
    if (paperdoll != 0)
    {
        delete paperdoll;
        paperdoll = 0;
    }
    GUIScene::Close();
}

// FUNCTION: 0x0073BF60
void GUI::GUICharacterRecord::UpdatePaperdoll(float dt)
{
    GUIPaperdoll *p = paperdoll;
    if (p != 0)
    {
        p->Update(dt);
    }
}

// FUNCTION: 0x0073BF80
void GUI::GUICharacterRecord::ForScript_SetGameCompletionPercentage(float percentage)
{
    attr.Set(min(max(percentage, 0.0f), 100.0f));
}

// FUNCTION: 0x0073BFF0
GUI::GUICharacterRecord::~GUICharacterRecord()
{
    ClearTokenObject("GUICharacterRecord");
    if (paperdoll != 0)
    {
        paperdoll->UnregisterToken();
    }
    delete paperdoll;
}

// FUNCTION: 0x0073C0E0 [thunk]:GUI::GUICharacterRecord::`vector deleting destructor'

// FUNCTION: 0x0073C0F0 [thunk]:GUI::GUICharacterRecord::`vector deleting destructor'

// FUNCTION: 0x0073C100 [thunk]:GUI::GUICharacterRecord::`vector deleting destructor'

// FUNCTION: 0x0073C110 GUI::GUICharacterRecord::GetClassInfo

// FUNCTION: 0x0073C140 GUI::GUICharacterRecord::RegisterClass

// FUNCTION: 0x0073C180 GUI::GUICharacterRecord::GUICharacterRecord

// FUNCTION: 0x0073C1D0
void GUI::GUICharacterRecord::OnShow()
{
    DragonAgeGUISystem *gui = DragonAgeGUISystem::FromClient(*g_clientExoApp);
    unsigned int id = (gui ? gui->selectedChar : SelectedCharAttribute(-1)).Get();
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    if (g_clientExoApp != 0)
    {
        if (g_clientExoApp->GetModule() != 0)
        {
            CCModule *m = g_clientExoApp->GetModule();
            unsigned int module = m->CGameObject_data.Get();
            CScriptEvent *ev = new CScriptEvent();
            ev->type = ScriptConst::EVENT_TYPE_CHAR_RECORD_OPENED;
            ev->creator = module;
            ev->SetObject(0, id);
            AIMaster *am = g_clientExoApp->aiMaster;
            if (am != 0)
            {
                am->DeliverNow(module, module, 10, ev);
            }
        }
    }
    if (paperdoll != 0)
    {
        delete paperdoll;
        paperdoll = 0;
    }
    paperdoll = new GUIPaperdoll(0x10E, 0x1CB);
    paperdoll->RegisterTokens();
    paperdoll->RegisterClass();
    paperdoll->RefreshTokens();
    GUIScene::OnShow();
    ::GuiMovie *movie = g_scaleformManager->FindMovie(*filename.GetValueAddress());
    paperdoll->Refresh(creature, false, true);
    paperdoll->BindToMovie(movie);
    paperdoll->SetMode(0);
}

// FUNCTION: 0x0073C3B0
SmartData::SmartObject *GUI::GUICharacterRecord::Clone()
{
    return new GUICharacterRecord(*this);
}

// FUNCTION: 0x0073C420 GUI::GUICharacterRecord::`scalar deleting destructor'

// FUNCTION: 0x0073C440
GUI::GUICharacterRecord::GUICharacterRecord()
    : GUIScene(L"CharacterRecord", L"CharacterRecord", 3, 10, 0), paperdoll(0), attr(0.0f)
{
    SmartData::TokenManager::Get()->RegisterToken("GUICharacterRecord", this);
    AddNamedMember("GameCompletionPercentage", &attr);
}
