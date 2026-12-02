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
        AnimBase *a = pendingCreature->GetAnimation();
        if (a->HasAnyLodSlot())
        {
            do
            {
                Sleep(10);
                g_lodManager.Update(0.0f);
                a = pendingCreature->GetAnimation();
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
    : request(req), pendingCreature(0), source((CCCreature *)src), paperdoll((GUIPaperdoll *)pd), flagA(a), flagB(b)
{
    appearance.CopyFrom(((CCCreature *)src)->appearance);
}

// From
// src/GUI/0x007B2120_GUI_GUIPaperdoll_CommandCreateCreature_CommandCreateCreature.cpp
// FUNCTION: 0x007B2120
GUI::GUIPaperdoll::CommandCreateCreature::~CommandCreateCreature()
{
    if (pendingCreature)
    {
        delete pendingCreature;
    }
}

// From src/GUI/0x007C0BF0_GUI_GUIPaperdoll_CommandCreateCreature_Execute.cpp
// FUNCTION: 0x007C0BF0
void GUI::GUIPaperdoll::CommandCreateCreature::Execute()
{
    CCCreature *currentSource = paperdoll->sourceCreature;
    if (source != currentSource || request != paperdoll->creatureRequestId)
    {
        if (busy)
        {
            if (!pendingCreature->GetAnimation()->HasAnyLodSlot())
                busy = false;
        }
        if (!busy)
        {
            if (pendingCreature)
                delete pendingCreature;
            pendingCreature = 0;
        }
        return;
    }
    if (busy)
    {
        if (pendingCreature->GetAnimation()->HasAnyLodSlot())
            return;
        Graphics::IBaseObject *m = PaperdollModel(pendingCreature);
        m->SetFlagBits(0x2000);
        SetPlaceXYZVal(m, Math::Vector4f(0.0f, 0.0f, 0.0f));
        m->SetOrientation(&paperdoll->creatureOrientation);
        pendingCreature->ForScript_SetSoundSet(&source->soundSetName, 0);
        pendingCreature->GetAnimation()->voiceAtListener = true;
        void *tree = pendingCreature->GetAnimation()->GetClipRootTreeName(1);
        if (tree)
            pendingCreature->GetAnimation()->SetBlendTreePriority(tree, 0);
        pendingCreature->Play(1, 1.0f, -1.0f, 1);
        GUIPaperdoll *oldPaperdoll = paperdoll;
        if (oldPaperdoll->paperCreature.Get())
        {
            if (!flagB && oldPaperdoll->paperCreature.Get()->GetAnimation())
            {
                int id = paperdoll->paperCreature.Get()->GetAnimation()->currentAnimId;
                int t = paperdoll->paperCreature.Get()->GetAnimation()->GetAnimationTimeById(id);
                pendingCreature->Play(id, 1.0f, -1.0f, 1);
                pendingCreature->GetAnimation()->SetAnimationTimeById(id, (float)(t * 0.0010000000474974513));
            }
            GUIPaperdoll *portraitPaperdoll = paperdoll;
            if (portraitPaperdoll->paperCreature.Get()->portraitRenderer)
            {
                void *src = (void *)portraitPaperdoll->paperCreature.Get()->portraitProperties.Get();
                ((PortraitSettings *)pendingCreature->portraitProperties.Get())->CopyFrom(src);
                pendingCreature->UpdatePortrait();
            }
            paperdoll->RemovePaperCreature();
        }
        paperdoll->paperCreature.Set(pendingCreature);
        paperdoll->flag6C = 1;
        paperdoll->paperCreature.Get()->ResetFade();
        GUIPaperdoll *pd = paperdoll;
        pd->paperCreature.Get()->AddToScene(pd->p84);
        paperdoll->paperCreature.Get()->SetShownInRoom(1);
        if (paperdoll->paperdollMode == 1)
        {
            Graphics::IBaseObject *m2 = PaperdollModel(paperdoll->paperCreature.Get());
            m2->SetPlaceXYZ(&paperdoll->creaturePosition.x);
            m2->SetOrientation(&paperdoll->creatureOrientation);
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
        pendingCreature = 0;
        busy = false;
        paperdoll->UpdateCharGenScreenshot();
        AnimBase *a = paperdoll->sourceCreature->GetAnimation();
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
            if (pendingCreature)
                name = *(ECBase::ECString *)pendingCreature->GetNameText();
        }
    }
    else
    {
        pendingCreature = new CCCreature(-1, 0, 1);
        pendingCreature->movementController.SetAppearanceType(appearance.appearanceType, appearance.gender);
        pendingCreature->CreateAnimBase(appearance.GetModelKind(0));
        pendingCreature->SetTag(&g_paperCreatureTag);
        int key[2] = {0, 11};
        pendingCreature->scriptVariables.ForScript_SetLocalInt((const ScriptVariableKey *)key, 1, 1, true);
        pendingCreature->SetUnavailableLevels(14);
        pendingCreature->SetModelLodLevel(0);
        if (flagA)
        {
            appearance.morphRef = *(const Multithreading::SynchSafePointer<void> *)&s_pendingHeadMorph;
            s_pendingHeadMorph = 0;
        }
        pendingCreature->LoadAppearance((int)&appearance, 1, 0, 1);
        busy = true;
    }
}
