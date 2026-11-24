#pragma once
// GraphicsStructures::ObjectNodeMesh, from the exe: ObjectNode (+0), the renderable-node interface at +0x180 and the
// mesh interface IObjectNodeMesh at +0x1AC (the constructor 0x0055B8E5 stores its vftable 0x00AF8E04 there; the
// scalar deleting destructor's adjustors are {384}, {4}, {8}, {12}). Members: DAOAddressLibrary data/structs.csv.
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/IObjectNodeMesh.h"
#include "Multithreading/SynchSafePointer.h"

namespace Graphics {
// No header of its own yet: the renderable-node interface the mesh carries at +0x180 (0x2C bytes; its flags at +0x24
// are what SyncUmbraProperties compares).
class IRenderableNode {
public:
    virtual ~IRenderableNode();
    char pad[0x2c - 4];
};
}

namespace GraphicsStructures {
class ObjectNodeMesh : public ObjectNode, public Graphics::IRenderableNode, public IObjectNodeMesh {
public:
    virtual ~ObjectNodeMesh();                                    // 0x0055B280
    virtual void UpdateWorldTransform(void*, void*, void*);       // 0x0055A450
    virtual bool ApplyMorph(void*, int, int);
    virtual void BakeWorldPlacement();                            // 0x0055AD80
    virtual void CollectResourceFootprint(void*);                 // 0x0055A900
    virtual void GetMemoryFootprint(int*, int*);                  // 0x00559EB0
    virtual void* LockVertexBuffer(void**, unsigned int*);
    virtual void* LockIndexBuffer(unsigned int*, unsigned int*);
    virtual void UnlockVertexBuffer();                            // 0x0055A3B0
    virtual void UnlockIndexBuffer();                             // 0x0055A400
    virtual void SetVertexPositions(void*);                       // 0x0055ABD0
    virtual bool SetColor(void*);                                 // 0x00559E10
    virtual void ReplaceMesh();
    virtual void RebuildRenderMesh();

    int ptr1B0;                                // +0x1B0 (deferred-deleted by ~ObjectNodeMesh)
    unsigned short word1B4;                    // +0x1B4
    char pad1B6[0x1BC - 0x1B6];
    void* lightState1BC;                       // +0x1BC (released through GraphicsStructuresManager::ReleaseLightState)
    Multithreading::SynchSafePointer<void> sp1C0;  // +0x1C0 (released by the destructor: 0x00538F30)
};
}
