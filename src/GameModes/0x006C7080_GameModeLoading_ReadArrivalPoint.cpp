#include <string>
#include "Gff4/StructReader.h"
#include "Math/Vector3.h"
#include "CResRef.h"
#include "CCArea.h"
#include "CSAreaList.h"
#include "CCModule.h"
#include "CCObject.h"
#include "CCPlayer.h"
#include "ModuleResourceManager.h"
#include "CClientExoApp.h"
#include "ArrivalPoint.h"
#include "GameModeLoading.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
#include <xmmintrin.h>
 // namespace std
 // namespace Gff4
 // namespace SmartData
namespace ECBase
{
struct ECString;
}
struct Vector4
{
    float x, y, z, w;
};
class CCreature
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual CCObject* vf10();
};
class CWayPoint
{
  public:
    char pad[0x120];
    __m128 position, facing;
};
extern CClientExoApp* g_clientExoApp;
// FUNCTION: 0x006C7080
bool GameModeLoading::ReadArrivalPoint(ArrivalPoint* ap)
{
    bool result = false;
    Gff4::StructReader row = g_clientExoApp->GetModule()->GetAreaRowByTag(ap->areaTag);
    if (!row.dataPtr)
        return false;
    ap->SetFromWString(row.ReadWStringById(0xcdd, std::wstring()));
    ModuleResourceManager* mgr = g_clientExoApp->moduleResourceManager;
    if (mgr)
    {
        std::wstring area;
        mgr->GetAreaListName(&area);
        if (ap->EqualsWString(&area) && g_clientExoApp->GetModule()->areaList)
        {
            CCPlayer* player = g_clientExoApp->player;
            if (player && player->GetControlledCreature())
            {
                CCObject* object = player->GetControlledCreature()->vf10();
                CSAreaList* list = g_clientExoApp->GetModule()->areaList;
                CCArea* found = list->FindArea((ECBase::ECString*)&ap->areaTag);
                if (found)
                {
                    int current = object->areaId;
                    if (current == found->CGameObject_data.Get())
                        return false;
                    CWayPoint* wp = g_clientExoApp->GetWayPointById(
                        g_clientExoApp->GetModule()->GetWaypointIdByTag(&ap->waypointTag));
                    if (ap->waypointTag.size && wp)
                    {
                        ap->position = wp->position;
                        ap->facing = wp->facing;
                    }
                    else
                    {
                        __declspec(align(16)) Vector3 down = {0, 0, -1};
                        char isDown = (char)Vector3::Equals((Vector3*)&ap->facing, &down);
                        __declspec(align(16)) Vector4 v;
                        v.x = 0;
                        v.y = 0;
                        v.z = 0;
                        ap->position = *(__m128*)&v;
                        if (isDown)
                        {
                            v.x = 0;
                            v.y = 0;
                            v.z = -1;
                            ap->facing = *(__m128*)&v;
                        }
                        else
                        {
                            v.x = 0;
                            v.y = 1;
                            v.z = 0;
                            ap->facing = *(__m128*)&v;
                        }
                    }
                    SetLoadKind(5);
                    result = true;
                }
            }
        }
        else
        {
            SetLoadKind(4);
            result = true;
        }
    }
    return result;
}
