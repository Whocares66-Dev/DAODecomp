#include <vector>
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include <windows.h>
#include "GraphicsStructures/SpeedTreeModel/LodMeshArray.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/SpeedTreeModel/KindGeometry.h"  // verified class header (tools/adopt.py)

template<> struct FixedArray<void*> : GraphicsStructures::SpeedTreeModel::LodMeshArray {
    void Resize(unsigned int count);
};

namespace CSpeedTreeRT {
class ScopedGeometry {
    unsigned int storage[sizeof(SGeometry) / sizeof(unsigned int)];
public:
    __forceinline ScopedGeometry() { reinterpret_cast<SGeometry*>(storage)->SGeometry::SGeometry(); }
    __forceinline ~ScopedGeometry() { reinterpret_cast<SGeometry*>(storage)->~SGeometry(); }
};

class TreeBase {
public:
    int GetNumBranchLodLevels();
    int GetNumFrondLodLevels();
};
}

namespace GraphicsStructures { namespace SpeedTreeModel {

class SpeedTreeModel {
public:
    struct Lists {
        int unk0;
        int* p4;
        int** p8;
        int** pc;
    };

    int pad0[0x1ec / 4];
    KindGeometry branchGeometry;
    KindGeometry frondGeometry;
    int pad1[(0xaac - 0x56c) / 4];
    unsigned int kindMask;
    int pad2[(0xd3c - 0xab0) / 4];
    std::vector<unsigned int> d3cList;

    void BuildIndexBuffers(void* vertexBuffers, unsigned int baseVertex, unsigned int kind);
    void CreateLeafCardLodMeshes(void* buffer, unsigned int baseOffset);
    void CreateLeafMeshLodMeshes(void* buffer, unsigned int baseOffset);
};

// FUNCTION: 0x00536E80
void SpeedTreeModel::BuildIndexBuffers(void* vertexBuffers, unsigned int baseVertex, unsigned int kind)
{
    if ((kindMask & kind) == 0) {
        return;
    }
    Lists* lists = 0;
    KindGeometry* volatile geom = 0;
    unsigned int count = 0;
    CSpeedTreeRT::ScopedGeometry sg;
    switch ((int)kind) {
    case 1:
        geom = &branchGeometry;
        lists = reinterpret_cast<Lists*>(branchGeometry.sdkGeometry._Bytes);
        count = reinterpret_cast<CSpeedTreeRT::TreeBase*>(this)->GetNumBranchLodLevels();
        break;
    case 2:
        geom = &frondGeometry;
        lists = reinterpret_cast<Lists*>(frondGeometry.sdkGeometry._Bytes + 0x60);
        count = reinterpret_cast<CSpeedTreeRT::TreeBase*>(this)->GetNumFrondLodLevels();
        break;
    case 4:
        CreateLeafCardLodMeshes(vertexBuffers, baseVertex);
        return;
    case 8:
        CreateLeafMeshLodMeshes(vertexBuffers, baseVertex);
        return;
    case 0x100:
        return;
    }
    {
        FixedArray<unsigned int>* indices = &geom->indices;
        reinterpret_cast<FixedArray<void*>*>(indices)->Resize(count);
        D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
        Graphics::GraphicsDriver* dev = mgr->GetCurrentDriver();
        for (unsigned int i = 0; i < count; ++i) {
            unsigned int value = 0;
            if (lists->p4[i] != 0) {
                int n = *lists->p8[i];
                void* buf = dev->CreateIndexStream((const void*)*lists->pc[i], n * 4, 2, 1);
                unsigned int tmpBuf = (unsigned int)buf;
                d3cList.push_back(tmpBuf);
                KindGeometry* current = geom;
                value = (unsigned int)dev->CreateIndexedBatch(buf, vertexBuffers, n, 1, baseVertex, 0, 0,
                                  current->vertexElements, current->vertexCount, 0, 0);
            }
            LodMeshArray* array = reinterpret_cast<LodMeshArray*>(&geom->indices);
            void** dest = i >= array->count ? &LodMeshArray::s_default : &array->data[i];
            *dest = reinterpret_cast<void*>(value);
        }
    }
}

} }
