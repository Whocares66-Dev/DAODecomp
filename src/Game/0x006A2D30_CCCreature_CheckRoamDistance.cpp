#include "CCCreature.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "CScriptEvent.h"
#include "ObjectTimer.h"
#include <math.h>

// FUNCTION: 0x006A2D30
void CCCreature::CheckRoamDistance()
{
    if (roamDistance != 0.0f)
    {
        if (roamCheckTimer > 2000)
        {
            float d = Math::Vector4f::Distance(roamCenter, position);
            float a = fabsf(d);
            if (a > roamDistance)
            {
                if (!roamReturnPending)
                {
                    CScriptEvent* ev = new CScriptEvent();
                    ev->type = 0x61;
                    g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, CGameObject_data.Get(), CGameObject_data.Get(), 10, (int)ev);
                    roamReturnPending = true;
                }
            }
            else
            {
                roamReturnPending = false;
            }
            roamCheckTimer = 0;
        }
        roamCheckTimer = roamCheckTimer + objectTimer->unk8;
    }
}