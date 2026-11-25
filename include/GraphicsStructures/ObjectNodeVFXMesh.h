#pragma once
// Drafted by tools/gen_headers.py for GraphicsStructures::ObjectNodeVFXMesh: verify and fix; every line is from what matched files prove.
// sizeof 0x1E0 (structs.csv / matched files), 0 virtual slots own, 2 overrides.
#include "GraphicsStructures/ObjectNodeMesh.h"
#include <stddef.h>

namespace GraphicsStructures {
class ObjectNodeVFXMesh : public GraphicsStructures::ObjectNodeMesh {
public:
    virtual ~ObjectNodeVFXMesh();  // override slot 0, 0x0055B660
    virtual void* GetExportValue(int,unsigned char*);  // override slot 14, 0x00559FC0
    // ObjectNodeMesh.h declares only 33 of the exe's 37 slots; the last four are declared here so that the vftable
    // length is right (they belong to ObjectNodeMesh: GetMeshChunkFlag_0x1D0, GetBounds, and two byte getters)
    virtual int vf84();  // slot 33, 0x0055A370 ObjectNodeMesh::GetMeshChunkFlag_0x1D0
    virtual void* vf88();  // slot 34, 0x0055A390 ObjectNodeMesh::GetBounds
    virtual unsigned char vf8C();  // slot 35, 0x0055B460 (returns the byte at +0x1C9)
    virtual unsigned char vf90();  // slot 36, 0x0055B470 (returns the byte at +0x1CA)
    // virtual ~ObjectNodeVFXMesh();  // override slot 0 of the table at +4, 0x0055B4D0 (not declared: secondary table)
    // virtual ~ObjectNodeVFXMesh();  // override slot 0 of the table at +8, 0x0055B4E0 (not declared: secondary table)
    // virtual ~ObjectNodeVFXMesh();  // override slot 0 of the table at +12, 0x0055B500 (not declared: secondary table)
    // virtual void Render(void*);  // override slot 5 of the table at +384, 0x0055AA90 (not declared: secondary table)
    // virtual void SetClearColor(float* rgba);  // override slot 10 of the table at +384, 0x004597B0 (not declared: secondary table)
    // virtual void RenderPasses(void*, void*, void*);  // override slot 17 of the table at +384, 0x0055AAD0 (not declared: secondary table)
    // virtual ~ObjectNodeVFXMesh();  // override slot 34 of the table at +384, 0x0055B4F0 (not declared: secondary table)
    // virtual ~ObjectNodeVFXMesh();  // override slot 0 of the table at +428, 0x0055B510 (not declared: secondary table)
    static void* Construct(void* where, void* owner, void* blueprint);  // 0x0057CB80
    ObjectNodeVFXMesh(void* owner, void* blueprint);  // 0x0055B9E0

    int field1D0;  // +0x1D0
    char pad_01D4[0xC];  // +0x1D4 to the end, nothing proves a field
};
}
typedef char GraphicsStructures__ObjectNodeVFXMesh_off_field1D0[offsetof(GraphicsStructures::ObjectNodeVFXMesh, field1D0) == 0x1D0 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeVFXMesh_size[sizeof(GraphicsStructures::ObjectNodeVFXMesh) == 0x1E0 ? 1 : -1];
