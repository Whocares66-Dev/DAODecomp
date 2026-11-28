#include "GUI/GUIPaperdoll.h"
#include "CCCreature.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "CAppearance.h"
#include "CClientExoApp.h"
#include "GameModeController.h"
#include "Graphics/IBaseObject.h"
#include "LodManager.h"
#include "PortraitSettings.h"
#include "ScriptVariableTable.h"
#include "ECBase/ECString.h"
#include "Multithreading/SynchSafePointer.h"
#include <windows.h>

extern LodManager g_lodManager;
extern CClientExoApp *g_clientExoApp;
extern int g_paperCreatureTag;

namespace GraphicsStructures
{
class Object;
}

namespace GUI
{
void CopyEquipmentToPaperCreature(GraphicsStructures::Object *, GraphicsStructures::Object *, CCCreature *);
}

using GUI::GUIPaperdoll;
typedef GUI::GUIPaperdoll::CommandCreateCreature CommandCreateCreature;

__forceinline Graphics::IBaseObject *PaperdollModel(CCObject *c)
{
    void *p = c->CCObject::GetModelObject();
    return (Graphics::IBaseObject *)((p ? (char *)p - 8 : 0) + 8);
}

__forceinline void SetPlaceXYZVal(Graphics::IBaseObject *m, const Math::Vector4f &pos)
{
    m->SetPlaceXYZ(&pos.x);
}

// From src/GUI/0x007B1680_GUI_GUIPaperdoll_CommandCreateCreature_Finish.cpp
// FUNCTION: 0x007B1680
void GUI::GUIPaperdoll::CommandCreateCreature::Finish()
{
    if (busy)
    {
        AnimBase *a = unk200->GetAnimation();
        if (a->HasAnyLodSlot())
        {
            do
            {
                Sleep(10);
                g_lodManager.Update(0.0f);
                a = unk200->GetAnimation();
            } while (a->HasAnyLodSlot());
        }
        Execute();
        busy = false;
    }
}

// From
// src/GUI/0x007B2070_GUI_GUIPaperdoll_CommandCreateCreature_CommandCreateCreature.cpp
// FUNCTION: 0x007B2070
CommandCreateCreature::CommandCreateCreature(int req, void *src, void *pd, bool a, bool b)
    : request(req), unk200(0), source((CCCreature *)src), paperdoll((GUIPaperdoll *)pd), flagA(a), flagB(b)
{
    appearance.CopyFrom(((CCCreature *)src)->appearance);
}

// From
// src/GUI/0x007B2120_GUI_GUIPaperdoll_CommandCreateCreature_CommandCreateCreature.cpp
// FUNCTION: 0x007B2120
GUI::GUIPaperdoll::CommandCreateCreature::~CommandCreateCreature()
{
    if (unk200)
    {
        delete unk200;
    }
}

// From src/GUI/0x007C0BF0_GUI_GUIPaperdoll_CommandCreateCreature_Execute.cpp
// FUNCTION: 0x007C0BF0
void GUI::GUIPaperdoll::CommandCreateCreature::Execute()
{
    CCCreature *currentSource = paperdoll->unk58;
    if (source != currentSource || request != paperdoll->unk2F0)
    {
        if (busy)
        {
            if (!unk200->GetAnimation()->HasAnyLodSlot())
                busy = false;
        }
        if (!busy)
        {
            if (unk200)
                delete unk200;
            unk200 = 0;
        }
        return;
    }
    if (busy)
    {
        if (unk200->GetAnimation()->HasAnyLodSlot())
            return;
        Graphics::IBaseObject *m = PaperdollModel(unk200);
        m->SetFlagBits(0x2000);
        SetPlaceXYZVal(m, Math::Vector4f(0.0f, 0.0f, 0.0f));
        m->SetOrientation(&paperdoll->field_0x120);
        unk200->ForScript_SetSoundSet(&source->soundSetName, 0);
        unk200->GetAnimation()->voiceAtListener = true;
        void *tree = unk200->GetAnimation()->GetClipRootTreeName(1);
        if (tree)
            unk200->GetAnimation()->SetBlendTreePriority(tree, 0);
        unk200->Play(1, 1.0f, -1.0f, 1);
        GUIPaperdoll *oldPaperdoll = paperdoll;
        if (oldPaperdoll->paperCreature.Get())
        {
            if (!flagB && oldPaperdoll->paperCreature.Get()->GetAnimation())
            {
                int id = paperdoll->paperCreature.Get()->GetAnimation()->currentAnimId;
                int t = paperdoll->paperCreature.Get()->GetAnimation()->GetAnimationTimeById(id);
                unk200->Play(id, 1.0f, -1.0f, 1);
                unk200->GetAnimation()->SetAnimationTimeById(id, (float)(t * 0.0010000000474974513));
            }
            GUIPaperdoll *portraitPaperdoll = paperdoll;
            if (portraitPaperdoll->paperCreature.Get()->portraitRenderer)
            {
                void *src = (void *)portraitPaperdoll->paperCreature.Get()->portraitProperties.Get();
                ((PortraitSettings *)unk200->portraitProperties.Get())->CopyFrom(src);
                unk200->UpdatePortrait();
            }
            paperdoll->RemovePaperCreature();
        }
        paperdoll->paperCreature.Set(unk200);
        paperdoll->flag6C = 1;
        paperdoll->paperCreature.Get()->ResetFade();
        GUIPaperdoll *pd = paperdoll;
        pd->paperCreature.Get()->AddToScene(pd->p84);
        paperdoll->paperCreature.Get()->SetShownInRoom(1);
        if (paperdoll->unk140 == 1)
        {
            Graphics::IBaseObject *m2 = PaperdollModel(paperdoll->paperCreature.Get());
            m2->SetPlaceXYZ(&paperdoll->field_0x130.x);
            m2->SetOrientation(&paperdoll->field_0x120);
        }
        if (g_clientExoApp->gameModeController->GetGameMode() != 11)
        {
            paperdoll->UpdateCamera(0);
        }
        else
        {
            GUIPaperdoll *cameraPaperdoll = paperdoll;
            if (cameraPaperdoll->attr144.Get() == 1)
                cameraPaperdoll->UpdateCamera(1);
        }
        unk200 = 0;
        busy = false;
        paperdoll->UpdateCharGenScreenshot();
        AnimBase *a = paperdoll->unk58->GetAnimation();
        AnimBase *b = paperdoll->paperCreature.Get()->GetAnimation();
        if (a && b)
        {
            Graphics::IBaseObject *px = a->modelLods->currentModel;
            GraphicsStructures::Object *x = (GraphicsStructures::Object *)(px ? (char *)px - 8 : 0);
            Graphics::IBaseObject *py = b->modelLods->currentModel;
            GraphicsStructures::Object *y = (GraphicsStructures::Object *)(py ? (char *)py - 8 : 0);
            GUI::CopyEquipmentToPaperCreature(x, y, paperdoll->paperCreature.Get());
        }
        else
        {
            ECBase::ECString name;
            if (unk200)
                name = *(ECBase::ECString *)unk200->GetNameText();
        }
    }
    else
    {
        unk200 = new CCCreature(-1, 0, 1);
        unk200->movementController.SetAppearanceType(appearance.appearanceType, appearance.gender);
        unk200->CreateAnimBase(appearance.GetModelKind(0));
        unk200->SetTag(&g_paperCreatureTag);
        int key[2] = {0, 11};
        unk200->scriptVariables.ForScript_SetLocalInt((const ScriptVariableKey *)key, 1, 1, true);
        unk200->SetUnavailableLevels(14);
        unk200->SetModelLodLevel(0);
        if (flagA)
        {
            appearance.morphRef = *(const Multithreading::SynchSafePointer<void> *)&s_pendingHeadMorph;
            s_pendingHeadMorph = 0;
        }
        unk200->LoadAppearance((int)&appearance, 1, 0, 1);
        busy = true;
    }
}
