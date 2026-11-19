// Candidate for 0x0055B280 GraphicsStructures::ObjectNodeMesh::~ObjectNodeMesh.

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

class BoundSphere {
public:
    virtual ~BoundSphere();
};

namespace Graphics {
class IAnimatableNode {
public:
    virtual ~IAnimatableNode();
};
class ISimulatableNode {
public:
    virtual ~ISimulatableNode();
};
class IFaceAnimatableNode {
public:
    virtual ~IFaceAnimatableNode();
};
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
};
class IRenderableNode {
public:
    virtual ~IRenderableNode();
    char pad[0x2c - 4];
};
}

namespace GraphicsStructures {
class IObjectNodeMesh {
public:
    virtual ~IObjectNodeMesh() {}
};

class ObjectNode : public Graphics::IAnimatableNode, public Graphics::ISimulatableNode, public Graphics::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    virtual ~ObjectNode();
    char pad0[0x164 - 0x10];
    BoundSphere* boundSphere164;
    char pad1[0x180 - 0x168];
};

class ObjectNodeMesh : public ObjectNode, public Graphics::IRenderableNode, public IObjectNodeMesh {
public:
    virtual ~ObjectNodeMesh();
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
    if (boundSphere164 != 0) {
        delete boundSphere164;
        boundSphere164 = 0;
    }
    void* ls = lightState1BC;
    if (ls != 0 && ((char*)ls)[0x21c] == 0) {
        GraphicsStructuresManager::Get()->ReleaseLightState(ls);
    }
    lightState1BC = 0;
}
