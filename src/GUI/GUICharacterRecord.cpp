#include "PCH/GUIPCH.h"
#include "GUI/GUICharacterRecord.h"
#include "GUI/GUIScene.h"
#include "GUI/GUIPaperdoll.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/ScaleformManager.h"
#include "AIMaster.h"
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "CCModule.h"
#include "CScriptEvent.h"
#include "ECBase/ECString.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "SmartData/TokenManager.h"

extern GUI::ScaleformManager *g_scaleformManager;

Messages::ClassInfo GUI::GUICharacterRecord::s_classInfo = {-1, 0};

typedef SmartData::Attribute<unsigned int, ObjectIDMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    SelectedCharAttribute;

static __forceinline void ClearRecordToken(const ECBase::ECString &name)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    tm->ClearObject(tm->tokens.GetMemberId((void *)&name));
}

static __forceinline void RegisterRecordAttribute(SmartData::IAttribute *attributes, SmartData::IAttribute *member,
                                                  const ECBase::ECString &name)
{
    unsigned int hash = Crc32Wide(name.c_str(), name.size());
    attributes->AddMember(hash, member);
    attributes->SetMemberName(const_cast<ECBase::ECString *>(&name), hash);
}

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
void GUI::GUICharacterRecord::ForScript_SetGameCompletionPercentage(float param_1)
{
    float v;
    if (param_1 > 0.0f)
    {
        v = param_1;
    }
    else
    {
        v = 0.0f;
    }
    if (v < 100.0)
    {
        if (param_1 > 0.0f)
        {
            v = param_1;
        }
        else
        {
            v = 0.0f;
        }
    }
    else
    {
        v = 100.0f;
    }
    attr.Set(v);
}

// FUNCTION: 0x0073BFF0
GUI::GUICharacterRecord::~GUICharacterRecord()
{
    ClearRecordToken("GUICharacterRecord");
    if (paperdoll != 0)
    {
        paperdoll->UnregisterToken();
    }
    delete paperdoll;
}

// FUNCTION: 0x0073C110
Messages::ClassInfo *GUI::GUICharacterRecord::GetClassInfo()
{
    return StaticClassInfo();
}

// The executable leaves EAX unspecified when the class is already registered.
// FUNCTION: 0x0073C140
void GUI::GUICharacterRecord::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
    }
}

// FUNCTION: 0x0073C180
GUI::GUICharacterRecord::GUICharacterRecord(const GUICharacterRecord &other)
    : GUIScene(other), paperdoll(other.paperdoll), attr(other.attr)
{
}

// FUNCTION: 0x0073C1D0
void GUI::GUICharacterRecord::OnShow()
{
    int creature;
    DragonAgeGUISystem *gui = (DragonAgeGUISystem *)g_clientExoApp->guiSystem;
    unsigned int id = (gui != 0 ? &gui->selectedChar : &SelectedCharAttribute((unsigned int &)(creature = -1)))->Get();
    creature = (int)g_clientExoApp->GetCreatureById(id);
    if (g_clientExoApp != 0)
    {
        if (g_clientExoApp->GetModule() != 0)
        {
            CCModule *m = g_clientExoApp->GetModule();
            unsigned int module = m->CGameObject_data.Get();
            CScriptEvent *ev = new CScriptEvent();
            ev->type = 0x5F;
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
    paperdoll->Refresh((void *)creature, false, true);
    paperdoll->BindToMovie(movie);
    paperdoll->SetMode(0);
}

// FUNCTION: 0x0073C3B0
SmartData::SmartObject *GUI::GUICharacterRecord::Clone()
{
    return new GUICharacterRecord(*this);
}

// FUNCTION: 0x0073C440
GUI::GUICharacterRecord::GUICharacterRecord()
    : GUIScene(L"CharacterRecord", L"CharacterRecord", 3, 10, 0), paperdoll(0), attr(0.0f)
{
    SmartData::TokenManager::Get()->RegisterToken("GUICharacterRecord", this);
    RegisterRecordAttribute(this, &attr, "GameCompletionPercentage");
}

// FUNCTION: 0x00735950
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                     SmartData::ObserverNotification>::Attribute(const float &) throw()
{
}
