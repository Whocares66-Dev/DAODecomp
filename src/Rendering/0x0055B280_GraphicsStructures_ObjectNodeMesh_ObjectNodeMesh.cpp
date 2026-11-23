// Candidate for 0x0055B280 GraphicsStructures::ObjectNodeMesh::~ObjectNodeMesh.

#include "GraphicsStructures/IObjectNodeMesh.h"  // verified class header (tools/adopt.py)
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
#include "Graphics/IAnimatableNode.h"  // verified class header (tools/adopt.py)

inline GraphicsStructures::IObjectNodeMesh::~IObjectNodeMesh() {}

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    ~SynchSafePointer();
};
}

namespace Eclipse {
class IGraphicsInternal {
public:
    void DeferDelete(unsigned int obj);
};
}

extern Eclipse::IGraphicsInternal* g_graphics;

void __cdecl operator_delete(void* p);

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

namespace Graphics {
class IRenderableNode {
public:
    virtual ~IRenderableNode();
    char pad[0x2c - 4];
};
}

namespace GraphicsStructures {
class ObjectNodeMesh : public ObjectNode, public Graphics::IRenderableNode, public IObjectNodeMesh {
public:
    virtual ~ObjectNodeMesh();
    virtual void UpdateWorldTransform(void*,void*,void*);
    virtual bool ApplyMorph(void*,int,int);
    virtual void BakeWorldPlacement();
    virtual void CollectResourceFootprint(void*);
    virtual void GetMemoryFootprint(int*,int*);
    virtual void* LockVertexBuffer(void**,unsigned int*);
    virtual void* LockIndexBuffer(unsigned int*,unsigned int*);
    virtual void UnlockVertexBuffer();
    virtual void UnlockIndexBuffer();
    virtual void SetVertexPositions(void*);
    virtual bool SetColor(void*);
    virtual void ReplaceMesh();
    virtual void RebuildRenderMesh();
    int ptr1B0;
    unsigned short word1B4;
    char pad2[0x1bc - 0x1b6];
    void* lightState1BC;
    Multithreading::SynchSafePointer<int> sp1C0;
};
}

// FUNCTION: 0x0055B280
GraphicsStructures::ObjectNodeMesh::~ObjectNodeMesh()
{
    if (ptr1B0 != 0) {
        Eclipse::IGraphicsInternal* gfx = g_graphics;
        if (gfx != 0 && EclipseGame::Get() != 0 && EclipseGame::Get()->flag25b == 0) {
            gfx->DeferDelete(ptr1B0);
        } else {
            void* p = (void*)ptr1B0;
            operator_delete(p);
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
