// Candidate for 0x0055B280 GraphicsStructures::ObjectNodeMesh::~ObjectNodeMesh.

#include "GraphicsStructures/IObjectNodeMesh.h"  // verified class header (tools/adopt.py)
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
#include "Graphics/IAnimatableNode.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/ObjectNodeMesh.h"

inline GraphicsStructures::IObjectNodeMesh::~IObjectNodeMesh() {}

namespace Eclipse {
class IGraphicsInternal {
public:
    void DeferDelete(unsigned int obj);
};
}

extern Eclipse::IGraphicsInternal* g_graphics;


class EclipseGame {
public:
    static EclipseGame* Get();
    char pad0[0x25b];
    char flag25b;
};

class GraphicsStructuresManager {
public:
    static GraphicsStructuresManager* Get();
    void ReleaseLightState(void* lightState);
};

// FUNCTION: 0x0055B280
GraphicsStructures::ObjectNodeMesh::~ObjectNodeMesh()
{
    if (ptr1B0 != 0) {
        Eclipse::IGraphicsInternal* gfx = g_graphics;
        if (gfx != 0 && EclipseGame::Get() != 0 && EclipseGame::Get()->flag25b == 0) {
            gfx->DeferDelete(ptr1B0);
        } else {
            void* p = (void*)ptr1B0;
            ::operator delete(p);
        }
        ptr1B0 = 0;
        word1B4 = 0;
    }
    if (boundSphere != 0) {
        delete boundSphere;
        boundSphere = 0;
    }
    void* ls = lightState1BC;
    if (ls != 0 && ((char*)ls)[0x21c] == 0) {
        GraphicsStructuresManager::Get()->ReleaseLightState(ls);
    }
    lightState1BC = 0;
}
