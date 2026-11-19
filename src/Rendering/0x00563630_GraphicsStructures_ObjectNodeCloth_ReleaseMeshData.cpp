namespace ECMemory {
void __cdecl Free(void* p);
}

namespace GraphicsStructures {

struct MeshBuffers {
    void* p00;
    int pad04[(0x14 - 0x04) / 4];
    void* p14;
    void* p18;
    int pad1C[(0x24 - 0x1C) / 4];
    void* p24;
    void* p28;
    int pad2C[(0x34 - 0x2C) / 4];
    void* p34;
};

class ObjectNodeCloth {
public:
    void ReleaseMeshData(MeshBuffers* meshData);
private:
    char pad0[0x445];
    bool unk445;
    char pad1[0x480 - 0x446];
    void* workingVertices;
};

}

// FUNCTION: 0x00563630
void GraphicsStructures::ObjectNodeCloth::ReleaseMeshData(MeshBuffers* meshData)
{
    if (meshData != 0) {
        if (meshData->p00 != 0) {
            ECMemory::Free(meshData->p00);
            meshData->p00 = 0;
        }
        if (meshData->p14 != 0) {
            ECMemory::Free(meshData->p14);
            meshData->p14 = 0;
        }
        if (meshData->p18 != 0) {
            ECMemory::Free(meshData->p18);
            meshData->p18 = 0;
        }
        if (meshData->p24 != 0) {
            ECMemory::Free(meshData->p24);
            meshData->p24 = 0;
        }
        if (meshData->p28 != 0) {
            ECMemory::Free(meshData->p28);
            meshData->p28 = 0;
        }
        if (meshData->p34 != 0) {
            ECMemory::Free(meshData->p34);
            meshData->p34 = 0;
        }
        ECMemory::Free(meshData);
        workingVertices = 0;
        unk445 = false;
    }
}
