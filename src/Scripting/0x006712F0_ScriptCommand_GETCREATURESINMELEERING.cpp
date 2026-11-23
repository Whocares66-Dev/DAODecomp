#include "MeleeRings.h"
// Isolate the header's abbreviated vector declaration from MeleeRings.h.
#define vector ScriptArrayHeaderVector
#include "ScriptArray.h"
#undef vector

// The creature stores three floats here, without the ring helper's alignment.
struct ScriptFacing { float x,y,z; };

#pragma warning(disable: 4483)
// Use the existing Vector3 ABI for the creature's unaligned facing storage.
extern "C" const ScriptFacing& __cdecl __identifier("?UnitY@Vector3@@SAABU1@XZ")();
extern "C" float __cdecl __identifier("?SignedAngleBetween@Vector3@@SAMABU1@0@Z")(const ScriptFacing&, const ScriptFacing&);

namespace Core { template<class T> T* VectorAt(unsigned int index); }
typedef unsigned int* (__thiscall *VectorAtCall)(void*, unsigned int);

class GroupHostility {
public:
    int ForScript_IsObjectHostile(unsigned int a, unsigned int b);
};

class CCCreature {
public:
    char pad0[0x130];
    ScriptFacing facing;
    char pad13C[0xa08];
    MeleeRings meleeRings;
};

class CClientExoApp {
public:
    char pad0[0x1b0];
    GroupHostility* groupHostility;
    CCCreature* GetCreatureById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPopFloat(float* out);
    int StackPopInteger(int* out);
    int StackPushArray(int* arr);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETCREATURESINMELEERING(int, int);
};

// FUNCTION: 0x006712F0
int ScriptCommand::GETCREATURESINMELEERING(int, int argc)
{
    unsigned int objectId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    float start = 0.0f;
    float end = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&start) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&end) == 0)
        return -639;
    int hostileOnly = 0;
    if (g_pVirtualMachine->StackPopInteger(&hostileOnly) == 0)
        return -639;
    int ringIndex = 0;
    if (argc > 4) {
        if (g_pVirtualMachine->StackPopInteger(&ringIndex) == 0)
            return -639;
    }
    std::vector<int> bodies(0);
    CCCreature* creature = g_clientExoApp->GetCreatureById(objectId);
    if (creature != 0) {
        float angle = __identifier("?SignedAngleBetween@Vector3@@SAMABU1@0@Z")(creature->facing, __identifier("?UnitY@Vector3@@SAABU1@XZ")());
        start = angle + start;
        end = angle + end;
        MeleeRings* rings = &creature->meleeRings;
        rings->GetBodiesInArc(&bodies, start, end, ringIndex);
        if (hostileOnly == 1) {
            unsigned int index = 0;
            while (index < bodies._Size()) {
                GroupHostility* hostility = g_clientExoApp->groupHostility;
                if (hostility->ForScript_IsObjectHostile(objectId,
                        *((VectorAtCall)&Core::VectorAt<unsigned int>)(&bodies, index)) == 0)
                    reinterpret_cast<ECBase::ECDynArray<unsigned int>*>(&bodies)->RemoveAt(index);
                else
                    ++index;
            }
        }
    }
    ScriptArray result(reinterpret_cast<std::ScriptArrayHeaderVector<int>*>(&bodies));
    if (g_pVirtualMachine->StackPushArray(&result.tag) == 0)
        return -638;
    return 0;
}

