// The original translation unit of the object 0x00A57F70..0x00A580E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "SmartData/Attribute.h"
#include "Gff4/BlockRef.h"
#include "CGameObject.h"
#include "ECBase/ECString.h"
#include "Gff4/Template.h"
#include "RimLoadedMessage.h"
#include "Messages/DataStream.h"
#include <new>

// From src/Game/0x00A57F70_CGameObject_GetDebugString.cpp
// FUNCTION: 0x00A57F70
void CGameObject::GetDebugString(void *outString)
{
    if (AsModule())
    {
        ((ECBase::ECString *)outString)->Assign(L"CModule");
        return;
    }
    if (AsArea())
    {
        ((ECBase::ECString *)outString)->Assign(L"CArea");
        return;
    }
    if (GetCreature())
    {
        ((ECBase::ECString *)outString)->Assign(L"CCreature");
        return;
    }
    if (AsItem())
    {
        ((ECBase::ECString *)outString)->Assign(L"CItem");
        return;
    }
    if (AsTrigger())
    {
        ((ECBase::ECString *)outString)->Assign(L"CTrigger");
        return;
    }
    if (AsWayPoint())
    {
        ((ECBase::ECString *)outString)->Assign(L"CWaypoint");
        return;
    }
    if (AsProjectile())
    {
        ((ECBase::ECString *)outString)->Assign(L"CProjectile");
        return;
    }
    if (AsPlaceable())
    {
        ((ECBase::ECString *)outString)->Assign(L"CPlaceable");
        return;
    }
    if (AsAreaOfEffectObject())
    {
        ((ECBase::ECString *)outString)->Assign(L"CAreaOfEffectObject");
        return;
    }
    if (AsVisualEffect())
    {
        ((ECBase::ECString *)outString)->Assign(L"CCVisualEffect");
        return;
    }
    if (AsObject())
    {
        ((ECBase::ECString *)outString)->Assign(L"CCObject");
        return;
    }
    ((ECBase::ECString *)outString)->Assign(L"CGameObject");
}
