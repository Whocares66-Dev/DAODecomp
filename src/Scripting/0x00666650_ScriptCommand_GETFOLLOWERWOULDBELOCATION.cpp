#include "CCCreature.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "CScriptLocation.h"
#include "CVirtualMachine.h"
#include "Math/Vector4f.h"
#include "ScriptCommand.h"

// The formation lookup returns its success flag in AL.
typedef bool (CCParty::*FormationLookup)(float *, unsigned int);

// FUNCTION: 0x00666650
int ScriptCommand::GETFOLLOWERWOULDBELOCATION(int, int)
{
    int followerId = -1;
    if (g_pVirtualMachine->StackPopObject(&followerId) == 0)
        return -639;

    Math::Vector4f position(0.0f, 0.0f, 0.0f);
    bool found = (g_clientExoApp->GetParty()->*reinterpret_cast<FormationLookup>(
                                                   &CCParty::GetFollowerFormationPositionForControlled))(
        reinterpret_cast<float *>(followerId), reinterpret_cast<unsigned int>(&position));
    CScriptLocation *location = new CScriptLocation;
    if (found)
    {
        CCCreature *creature = g_clientExoApp->GetControlledCreature();
        location->area = creature->areaId;
        *reinterpret_cast<__m128 *>(&location->position) = position.v;
        *reinterpret_cast<__m128 *>(&location->orientation) = creature->orientation.v;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(1, location) == 0)
        return -638;

    delete location;
    return 0;
}
