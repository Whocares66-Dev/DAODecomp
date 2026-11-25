#include "CResRef.h"
#include "CCArea.h"
#include "CClientExoApp.h"
#include "CCObject.h"
#include "CCPlaceable.h"
#include "CCCreature.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
// Candidate for 0x006A91E0 CCCreature::ForScript_SpawnBodyBag.






#include "Stub.h"



extern CClientExoApp* g_clientExoApp;




// FUNCTION: 0x006A91E0
void CCCreature::ForScript_SpawnBodyBag(bool flag)
{
    static const char* s_bodyBagTemplateResRef;
    unsigned int none = 0xffffffff;
    if (GetDecayBehaviour() == 3)
    {
        SetDecayDelay(1000);
    }
    if (!flag)
    {
        if (IsDead() == 0)
        {
            return;
        }
        if (!HasLootableItems() && bodyBagId == none)
        {
            return;
        }
        if (creaturePoolRef != 0)
        {
            return;
        }
    }
    CCArea* area = (CCArea*)GetArea();
    if (area != 0)
    {
        CResRef resref;
        {
            ECBase::ECString name(s_bodyBagTemplateResRef);
            ((CResRef*)&resref)->CResRef::CResRef(name);
        }
        CCPlaceable* obj;
        if (bodyBagId == none)
        {
            obj = (CCPlaceable*)area->CreateObject(10, (ResRef *)(&resref), position);
        }
        else
        {
            obj = g_clientExoApp->GetPlaceableById(bodyBagId);
        }
        if (obj != 0)
        {
            AddInteractiveEffect();
            bodyBagId = obj->CGameObject_data.Get();
            obj->lootableObjectId = CGameObject_data.Get();
            obj->SetPosition(position, false);
            obj->SetOrientation(orientation);
            obj->UpdateRoom();
            obj->SetIsBodyBag(1);
            obj->ForScript_SetPlot(1);
            obj->SetObjectInteractive(1);
            obj->ForScript_SetLocName(nameAttribute.GetAddress_0xC());
        }
    }
}




