// Candidate for 0x006C5C50 GameModeLoading::SwitchToArrivalArea.
#include <xmmintrin.h>
// RenderContext's scalar vector declaration is distinct from ArrivalPoint's SIMD vector.
#define Vector4f RenderContextVector4f
#include "Graphics.h"  // verified class header (tools/adopt.py)
#undef Vector4f
#define _interlockedbittestandset dao_windows_bittestandset
#define _interlockedbittestandreset dao_windows_bittestandreset
#include "CSAreaList.h"  // verified class header (tools/adopt.py)
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
// The shared arrival record protects its canonical dependency names from these macros.
#define wstring ArrivalWideString
#define CResRef ArrivalCResRef
#define ResRef ArrivalResRef
#include "ArrivalPoint.h"  // verified class header (tools/adopt.py)
#undef ResRef
#undef CResRef
#undef wstring
// The loading-state header carries its own ABI-compatible string declaration.
#define wstring LoadingStateString
#include "GameModeLoadingState.h"  // verified class header (tools/adopt.py)
#undef wstring

struct Vector3 {
    float x, y, z;
    static int __cdecl Equals(const Vector3* a, const Vector3* b);
};

__declspec(align(16)) struct Vector4 {
    float x, y, z, w;
};

class ISceneInstance;
class ChunkManager;
class CCArea;
class CSAreaList;
class CCModule;
class CCParty;
class CCPlayer;
class CCreature;

class Stub {
public:
    float* GetVector3_0xF0(float* out);
};

class ChunkManager {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual Stub* GetRoomAtIndex(int index);
};

extern Graphics* g_graphics;

class CCArea {
public:
    void UnloadRooms();
    void LoadStaticPhysicsFile(void* position);
    char pad0[0x180];
    std::wstring tag;
    char pad1[0x62c - 0x19c];
    ISceneInstance* scene;
    char pad2[0x658 - 0x630];
    ChunkManager* chunkManager;
};

class CCModule {
public:
    char pad0[0x2cc];
    CSAreaList* areaList;
    int GetWaypointIdByTag(void* tag);
};

class CCParty {
public:
    CCArea* GetControlledArea();
};

class CCreature {
public:
    char pad0[0x120];
    Vector3 position;
};

class CCPlayer {
public:
    char pad0[0x58];
    CCParty* party;
    CCreature* GetControlledCreature();
};

class CWayPoint {
public:
    char pad0[0x120];
    Vector4 position;
    Vector4 facing;
};

class CClientExoApp {
public:
    char pad0[0xd0];
    CCPlayer* player;
    CCModule* GetModule();
    CWayPoint* GetWayPointById(int id);
};

extern CClientExoApp* g_clientExoApp;

class GameModeLoading {
public:
    void SwitchToArrivalArea();
    char pad0[0x90];
    ArrivalPoint arrivalPoint;
    GameModeLoadingState* state;
};

// FUNCTION: 0x006C5C50
void GameModeLoading::SwitchToArrivalArea()
{
    CCPlayer* player = g_clientExoApp->player;
    if (player != 0) {
        CCParty* party = player->party;
        if (party != 0) {
        CCModule* module = g_clientExoApp->GetModule();
            if (module != 0) {
                CCArea* area = party->GetControlledArea();
                if (area != 0) {
                    area->UnloadRooms();
                }
                CCArea* arrival = (CCArea*)module->areaList->FindArea((ECBase::ECString*)&arrivalPoint.areaTag);
                if (arrival == 0) {
                    arrival = (CCArea*)module->areaList->GetAreaByIndex(0);
                    if (arrival == 0) {
                        return;
                    }
                    ((std::wstring&)arrivalPoint.areaTag) = arrival->tag;
                }
                if (arrival->scene != 0) {
                    typedef void (__thiscall *SetScene)(Graphics*, void*);
                    ((SetScene*)g_graphics->unk0)[8](g_graphics, arrival->scene);
                }
                if (arrivalPoint.waypointTag._Mysize != 0) {
                    int id = module->GetWaypointIdByTag(&arrivalPoint.waypointTag);
                    CWayPoint* wp = g_clientExoApp->GetWayPointById(id);
                    if (wp != 0) {
                        *(__m128*)&arrivalPoint.position = *(__m128*)&wp->position;
                        *(__m128*)&arrivalPoint.facing = *(__m128*)&wp->facing;
                    }
                }
 Vector4 fac; Vector4 arrPos; Vector4 zneg; Vector4 creaturePos;
                arrPos.x = arrivalPoint.position.x;
                arrPos.y = arrivalPoint.position.y;
                arrPos.z = arrivalPoint.position.z;

                fac.x = arrivalPoint.facing.x;
                fac.y = arrivalPoint.facing.y;
                fac.z = arrivalPoint.facing.z;
                CCreature* creature = player->GetControlledCreature();

                Vector3* cp = &creature->position;
                creaturePos.x = cp->x;
                creaturePos.y = cp->y;
                creaturePos.z = cp->z;
                zneg.x = 0.0f; zneg.y = 0.0f; zneg.z = -1.0f;
                if ((char)Vector3::Equals((Vector3*)&fac, (Vector3*)&zneg)) {
                    ChunkManager* cm = arrival->chunkManager;
                    if (cm != 0) {
                        Stub* room = cm->GetRoomAtIndex(0);
                        if (room != 0) {
                            float* p = room->GetVector3_0xF0(&zneg.x);
                            *(__m128*)&arrPos = *(__m128*)p;
                        }
                    }
                    *(__m128*)&arrivalPoint.position = *(__m128*)&arrPos;
                    fac.y = 1.0f;
                    fac.z = 0.0f;
                    *(__m128*)&arrivalPoint.facing = *(__m128*)&fac;
                }
                float* position = &creaturePos.x;
                if (state->loadedFromSave == 0) {
                    position = &arrPos.x;
                }
                arrival->LoadStaticPhysicsFile(position);
            }
        }
    }
}
