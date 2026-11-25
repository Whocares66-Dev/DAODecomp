#include <windows.h>
#include "GraphicsStructures/SpeedTreeModel.h"

namespace D3DDriver {
class D3DDevice {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54();
    virtual void* vf58(unsigned int a, unsigned int b, unsigned int c, unsigned int d);
    virtual void vf5C();
    virtual unsigned int vf60(void* a, void* b, unsigned int c, unsigned int d, unsigned int e,
                              unsigned int f, unsigned int g, unsigned int h, unsigned int i,
                              unsigned int j, unsigned int k);
};

class D3DGraphicsDriverManager {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18();
    virtual D3DDevice* vf1C();
    static D3DGraphicsDriverManager* Get();
};
}

namespace GraphicsStructures {
struct SdkLists {
    int unk0;
    int* p4;
    int** p8;
    int** pc;
};
class ScopedGeometry {
    unsigned int storage[sizeof(CSpeedTreeRT::SGeometry) / sizeof(unsigned int)];
public:
    __forceinline ScopedGeometry() { reinterpret_cast<CSpeedTreeRT::SGeometry*>(storage)->SGeometry::SGeometry(); }
    __forceinline ~ScopedGeometry() { reinterpret_cast<CSpeedTreeRT::SGeometry*>(storage)->~SGeometry(); }
};

// FUNCTION: 0x00536E80
void SpeedTreeModel::BuildIndexBuffers(void* vertexBuffers, unsigned int baseVertex, unsigned int kind)
{
    if ((kindMask & kind) == 0) {
        return;
    }
    SdkLists* lists = 0;
    KindGeometry* volatile geom = 0;
    unsigned int count = 0;
    ScopedGeometry sg;
    switch ((int)kind) {
    case 1:
        geom = &branchGeometry;
        lists = reinterpret_cast<SdkLists*>(branchGeometry.sdkGeometry._Bytes);
        count = GetNumBranchLodLevels();
        break;
    case 2:
        geom = &frondGeometry;
        lists = reinterpret_cast<SdkLists*>(frondGeometry.sdkGeometry._Bytes + 0x60);
        count = GetNumFrondLodLevels();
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
        indices->Resize(count);
        D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
        D3DDriver::D3DDevice* dev = mgr->vf1C();
        for (unsigned int i = 0; i < count; ++i) {
            unsigned int value = 0;
            if (lists->p4[i] != 0) {
                int n = *lists->p8[i];
                void* buf = dev->vf58(*lists->pc[i], n * 4, 2, 1);
                unsigned int tmpBuf = (unsigned int)buf;
                indexBufferHandles.push_back((void*)tmpBuf);
                KindGeometry* current = geom;
                value = dev->vf60(buf, vertexBuffers, n, 1, baseVertex, 0, 0,
                                  reinterpret_cast<unsigned int>(current->vertexElements), current->vertexCount, 0, 0);
            }
            SpeedTreeModel::LodMeshArray* array = reinterpret_cast<SpeedTreeModel::LodMeshArray*>(&geom->indices);
            void** dest = i >= array->count ? &SpeedTreeModel::LodMeshArray::s_default : &array->data[i];
            *dest = reinterpret_cast<void*>(value);
        }
    }
}

}
