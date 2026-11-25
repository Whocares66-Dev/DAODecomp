#include "EclipseGame.h"
#include "GroupHostility.h"
#include "CCCombatData.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "CameraControllerExplore.h"

struct RectI {
    int left;
    int top;
    int right;
    int bottom;
};

class WorldObject;
class Vec4;

// out of line in the exe: std::vector<unsigned int>::size 0x0067D390, one folded body for 4-byte elements
template<> std::vector<CCCreature**>::size_type std::vector<CCCreature**>::size() const;

extern CClientExoApp* g_clientExoApp;
unsigned char IsObjectOnScreen(WorldObject* object, const Vec4* offset, int marginX, int marginY);

// FUNCTION: 0x00770A10
bool CameraControllerExplore::IsHostileTargetInCentre(void* leader, void* partyList)
{
    static float s_hostileInCentreMarginFraction = 0.5f;
    bool result = false;
    GroupHostility* gh = g_clientExoApp->groupHostility;
    if (gh != 0) {
        ECBase::ECDynArray<unsigned int> ids(0);
        ECBase::ECDynArray<CCCreature**>* party = (ECBase::ECDynArray<CCCreature**>*)partyList;
        for (unsigned int i = 0; i < party->size(); ++i) {
            CCCreature* creature = *(*party)[i]; unsigned id = creature->combatData->attackTargetId;
            if (ids.IndexOf(id) == -1) {
                ids.push_back(id);
            }
        }
        RectI rect;
        EclipseGame::Get()->GetClientRect(&rect);
        float frac = s_hostileInCentreMarginFraction;
        int marginX = (int)(rect.right * frac);
        int marginY = (int)(rect.bottom * frac);
        for (unsigned int k = 0; k < ids.InlineSize(); ++k) {
            CCCreature* creature = g_clientExoApp->GetCreatureById(ids[k]);
            if (creature != 0 && (unsigned char)creature->IsActive() &&
                gh->IsCreatureHostile(leader, creature) != 0 &&
                IsObjectOnScreen((WorldObject*)creature, 0, marginX, marginY)) {
                result = true;
                break;
            }
        }
    }
    return result;
}
