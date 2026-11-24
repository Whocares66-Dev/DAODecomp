#include "ECBase/ECString.h"
#include <xutility>
#include <windows.h>
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace MaterialHeaderStd { using ::std::pair; }
#define std MaterialHeaderStd
#include "Graphics/MaterialStateOverride.h"
#undef std
// The one-argument Umbra method is named RemoveNode in the executable.
#define SELECT_REMOVE_NAME(_1, _2, NAME, ...) NAME
#define EXPAND_REMOVE_NAME(x) x
#define RemoveObject(...) EXPAND_REMOVE_NAME(SELECT_REMOVE_NAME(__VA_ARGS__, RemoveObject, RemoveNode))(__VA_ARGS__)
#include "Graphics/ISceneInstance.h"
#undef RemoveObject
#undef EXPAND_REMOVE_NAME
#undef SELECT_REMOVE_NAME
namespace ChunkHeaderStd { template<class T> class vector; }
#define std ChunkHeaderStd
#define CExteriorChunk ChunkTileExteriorChunk
#include "EC/ChunkTile.h"
#undef CExteriorChunk
#undef std

#include "ECBase/ECDynArray.h"

namespace ECMemory {
void __cdecl Free(void* p);
}

namespace Core {
template<class T> void VectorClear(T& array, bool flag);
}

namespace ECResMan {
class ResMan {
public:
    bool ReleaseRim(const ECBase::ECString& name);
};
ResMan* __cdecl Manager();
}

namespace GraphicsStructures {
class SpeedTreeForest {
public:
    void DeleteAllInstances();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual ~SpeedTreeForest();
};
}

// Core::VectorClear also takes the array in ecx in this executable.
typedef void (__thiscall *VectorClearProc)(ECBase::ECDynArray<GraphicsStructures::Object*>&, bool);

namespace EC {
class CExteriorChunk {
public:
    virtual ~CExteriorChunk();
    virtual void vf04();
    virtual void vf08();
    int pad0[3];
    void* owner;
    int roomId;                            // 0x14
    int pad1[(0x104 - 0x18) / 4];
    GraphicsStructures::SpeedTreeForest* forest104;                        // 0x104
    GraphicsStructures::SpeedTreeForest* forest108;                        // 0x108
    int pad2[(0x264 - 0x10c) / 4];
    int loadState;                         // 0x264
    int pad3[(0x2a8 - 0x268) / 4];
    ECBase::ECDynArray<GraphicsStructures::Object*> sceneObjects;
    int pad4[(0x308 - 0x2b8) / 4];
    ECBase::ECString names[2];              // 0x308
    ECBase::ECDynArray<ChunkTile*> chunks;  // 0x340: first at 0x344, last at 0x348
    void Unload(void* area, bool flag);
};

}

// FUNCTION: 0x005CE4C0
void EC::CExteriorChunk::Unload(void* area, bool flag)
{
    if (flag) {
        for (unsigned i = 0; i < chunks.size(); ++i) {
            chunks[i]->DropToCoarseDetail(area);
        }
        goto done;
    }
    {
        for (unsigned i = 0; i < chunks.size(); ++i) {
            chunks[i]->unk2BC = -1;
            chunks[i]->RemoveOtherDetailModels(area);
            delete chunks[i];
        }
    }
    ((ECBase::ECDynArray<unsigned int>*)&chunks)->Clear(false);
    loadState = 2;
    if (roomId == -3) {
        for (unsigned i = 0; i < sceneObjects.size(); ++i) {
            (*(Graphics::ISceneInstance**)((char*)area + 0x4e0))->RemoveObject(sceneObjects[i], false);
            delete sceneObjects[i];
        }
        ((VectorClearProc)&Core::VectorClear<ECBase::ECDynArray<GraphicsStructures::Object*> >)(sceneObjects, false);
        if (roomId != -3) goto rim;
    } else {
rim:
        for (int k = 0; k < 2; k++) {
            ECResMan::Manager()->ReleaseRim(names[k] + L".rim");
        }
    }
    if (forest104 != 0) {
        Renderer::EclipseUmbraScene* sc = *(Renderer::EclipseUmbraScene**)(*(int*)((char*)area + 0x4e0) + 0xd4);
        sc->RemoveNode(forest104);
        (*(Renderer::EclipseUmbraScene**)(*(int*)((char*)area + 0x4e0) + 0xd4))->RemoveNode(forest108);
        ((GraphicsStructures::SpeedTreeForest*)forest104)->DeleteAllInstances();
        if (forest104 != 0) {
            delete forest104;
        }
        forest104 = 0;
    }
    if (forest108 != 0) {
        ((GraphicsStructures::SpeedTreeForest*)forest108)->DeleteAllInstances();
        if (forest108 != 0) {
            delete forest108;
        }
        forest108 = 0;
    }
done:
    ((VectorClearProc)&Core::VectorClear<ECBase::ECDynArray<GraphicsStructures::Object*> >)(sceneObjects, false);
}
