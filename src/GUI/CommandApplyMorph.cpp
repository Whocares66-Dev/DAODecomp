#include "GUI/GUIPaperdoll.h"
#include "CCCreature.h"
#include "AnimBase.h"
#include "CAppearance.h"
#include "Graphics/IBaseObject.h"
#include "Multithreading/SynchSafePointer.h"

using namespace GUI;

// From src/GUI/0x007C1390_GUI_GUIPaperdoll_CommandApplyMorph_Execute.cpp
// FUNCTION: 0x007C1390
void GUIPaperdoll::CommandApplyMorph::Execute()
{
    ECBase::ECString name(this->paperdoll->paperCreature.Get()->soundSetName);
    {
        CCCreature *a = this->paperdoll->paperCreature.Get();
        CAppearance *ap = a->appearance;
        ap->morphRef.operator=(*(const Multithreading::SynchSafePointer<void> *)&GUIPaperdoll::s_pendingHeadMorph);
    }
    GUIPaperdoll *pd = this->paperdoll;
    {
        CCCreature *a = pd->paperCreature.Get();
        pd->RefreshPaperCreature(a->appearance);
    }
    {
        Multithreading::SynchSafePointer<void> tmp(0);
        CCCreature *a = this->paperdoll->paperCreature.Get();
        CAppearance *ap = a->appearance;
        ap->morphRef.operator=(tmp);
    }
    this->paperdoll->paperCreature.Get()->ForScript_SetSoundSet(&name, 0);
    this->paperdoll->paperCreature.Get()->GetAnimation()->voiceAtListener = true;
    GUIPaperdoll::s_pendingHeadMorph = 0;
    GUIPaperdoll *pd2 = this->paperdoll;
    if (pd2->attr144.Get() == 1)
    {
        pd2->SetModelParts3And4Flag(false);
    }
    if (this->paperdoll->paperdollMode == 1)
    {
        void *obj = this->paperdoll->paperCreature.Get()->CCObject::GetCurrentModel();
        char *base = obj ? (char *)obj - 8 : 0;
        Graphics::IBaseObject *ip = (Graphics::IBaseObject *)(base + 8);
        ip->SetPlaceXYZ(&this->paperdoll->creaturePosition.x);
        ip->SetOrientation(&this->paperdoll->creatureOrientation);
    }
    if (this->paperdoll->morphApplyRequestId == this->request)
    {
        this->paperdoll->UpdateCharGenScreenshot();
    }
}
