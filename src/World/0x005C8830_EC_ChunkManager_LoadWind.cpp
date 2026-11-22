// Candidate for 0x005C8830 EC::ChunkManager::LoadWind.

#include <stddef.h>

// Isolate incompatible private support declarations in the verified headers.
#define Vector3 WindVector3
#define ECDynArray WindDynArray
#define PointerArray WindPointerArray
#define FixedArray WindFixedArray
#include "GraphicsStructures/CSpeedTreeWind.h"  // verified class header (tools/adopt.py)
#undef FixedArray
#undef PointerArray
#undef ECDynArray
#undef Vector3

#define ISceneInstance AreaPhysicsSceneInstance
#define Vector4f AreaVector4f
#include "IAreaLayout.h"  // verified class header (tools/adopt.py)
#undef Vector4f
#undef ISceneInstance

#define wstring SceneWideString
#define vector SceneVector
#define IRoomLayout SceneRoomLayout
#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
#undef IRoomLayout
#undef vector
#undef wstring

namespace EC {
class ChunkManager : public IAreaLayout {
public:
    // MSVC reuses the base class tail padding for derived members.
    char pad1[0x4E0 - (offsetof(IAreaLayout, p4a4) + sizeof(int))];
    Graphics::ISceneInstance* scene4E0;
    char pad2[0x53C - 0x4E4];
    GraphicsStructures::CSpeedTreeWind* speedTreeWind;
    virtual ~ChunkManager();
    virtual void* GetLayoutChunk();
    void LoadWind();
};
}

// FUNCTION: 0x005C8830
void EC::ChunkManager::LoadWind()
{
    // The legacy area header has no named fields at these wind-name offsets.
    if (*(int*)((char*)this + 0x40) != 0) {
        scene4E0->EnableSpeedTreeWorld(true);
        GraphicsStructures::SpeedTreeWorld* world = scene4E0->speedTreeWorld;
        if (speedTreeWind != 0) {
            world->SetWind(0);
            delete speedTreeWind;
        }
        GraphicsStructures::CSpeedTreeWind* w =
            (GraphicsStructures::CSpeedTreeWind*)GraphicsStructures::CSpeedTreeWind::Create((void*)5);
        bool ok = w->LoadWnd((void*)((char*)this + 0x2C));
        if (ok) {
            speedTreeWind = w;
            world->SetWind(w);
            return;
        }
        scene4E0->EnableSpeedTreeWorld(false);
        if (w != 0) {
            delete w;
        }
        return;
    }
    scene4E0->EnableSpeedTreeWorld(false);
}
